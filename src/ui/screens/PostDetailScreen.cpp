#include "ui/screens/PostDetailScreen.h"

#include "ui/Style.h"
#include "ui/widgets/CommentRow.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/PostCard.h"

namespace {
constexpr float kInputBar = 64;
}

PostDetailScreen::PostDetailScreen(AppContext& ctx, int postId)
    : Screen(ctx), postId_(postId), input_("Add a comment..."), sendButton_("Post", [this] { send(); }) {
    input_.setMaxLength(Comment::kMaxLength);
    input_.setOnSubmit([this] { send(); });
}

bool PostDetailScreen::handleBack() {
    if (replyTo_ != 0) {  // first Esc cancels the reply
        replyTo_ = 0;
        input_.setPlaceholder("Add a comment...");
        return true;
    }
    return false;
}

void PostDetailScreen::send() {
    Result r = ctx_.services.comments().add(postId_, ctx_.me(), replyTo_, input_.text());
    if (!r) {
        ctx_.nav.toast(r.message(), ToastKind::Error);
        return;
    }
    input_.clear();
    replyTo_ = 0;
    input_.setPlaceholder("Add a comment...");
    scrollAfterRefresh_ = true;
    ctx_.nav.refreshAll();
}

void PostDetailScreen::refresh() {
    list_.clear();
    Post* p = ctx_.services.posts().find(postId_);
    if (!p || !ctx_.services.feed().canView(*p, ctx_.me())) {  // deleted, archived or hidden meanwhile
        ctx_.nav.pop();
        return;
    }
    list_.add(std::make_unique<PostCard>(ctx_, postId_, PostCard::Mode::Detail, [this] { input_.requestFocus(); }));
    auto roots = ctx_.services.comments().thread(postId_, ctx_.me());
    int total = 0;
    for (const auto& r : roots) total += 1 + r.totalReplies();
    list_.add(std::make_unique<Label>(total == 0 ? "No comments yet" : std::to_string(total) + (total == 1 ? " comment" : " comments"), LabelStyle::Heading));
    for (const auto& root : roots) addNode(root);
    if (scrollAfterRefresh_) {
        list_.scrollToBottom();
        scrollAfterRefresh_ = false;
    }
}

void PostDetailScreen::addNode(const CommentNode& node) {
    int id = node.comment->id();
    bool collapsed = collapsed_.count(id) > 0;
    list_.add(std::make_unique<CommentRow>(
        ctx_, id, node.depth, node.totalReplies(), collapsed,
        [this](int commentId) {
            Comment* target = ctx_.services.commentRepo().find(commentId);
            if (!target) return;
            replyTo_ = commentId;
            input_.setPlaceholder("Reply to " + ctx_.services.users().handleOf(target->authorId()) + "...");
            input_.requestFocus();
        },
        [this](int commentId) {   // collapse / expand the replies under this comment
            if (!collapsed_.erase(commentId)) collapsed_.insert(commentId);
            ctx_.nav.refreshAll();
        }));
    if (!collapsed)
        for (const auto& r : node.replies) addNode(r);
}

void PostDetailScreen::update(InputState& in) {
    list_.setBounds(Rect{area_.x, area_.y, area_.w, area_.h - kInputBar});
    list_.update(in);
    input_.setBounds(Rect{area_.x + Style::kPad, area_.bottom() - kInputBar + 10, area_.w - 2 * Style::kPad - 76, Style::kFieldHeight});
    sendButton_.setBounds(Rect{area_.right() - Style::kPad - 68, area_.bottom() - kInputBar + 10, 68, Style::kFieldHeight});
    input_.update(in);
    sendButton_.update(in);
}

void PostDetailScreen::draw() const {
    Theme& t = Theme::instance();
    Gfx::fillRect(area_, t.background());
    list_.draw();
    Rect bar{area_.x, area_.bottom() - kInputBar, area_.w, kInputBar};
    Gfx::fillRect(bar, t.surface());
    Gfx::line(bar.x, bar.y, bar.right(), bar.y, 1, t.border());
    input_.draw();
    sendButton_.draw();
}
