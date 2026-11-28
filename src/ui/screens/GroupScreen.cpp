#include "ui/screens/GroupScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/Spacer.h"
#include "ui/widgets/UserRow.h"

namespace {
constexpr float kInputBar = 64;

// A board message that moderators can tap to delete it.
class BoardLine : public Label {
public:
    BoardLine(const std::string& text, std::function<void()> onTap) : Label(text), onTap_(std::move(onTap)) {}
    void update(InputState& in) override {
        if (onTap_ && in.clickIn(bounds_)) onTap_();
    }
private:
    std::function<void()> onTap_;
};
}  // namespace

GroupScreen::GroupScreen(AppContext& ctx, int groupId)
    : Screen(ctx), groupId_(groupId), input_("Write to the group..."), sendButton_("Send", [this] { send(); }) {
    input_.setMaxLength(200);
    input_.setOnSubmit([this] { send(); });
}

std::string GroupScreen::title() const {
    Group* g = ctx_.services.groups().find(groupId_);
    return g ? g->name() : "Group";
}

void GroupScreen::send() {
    Result r = ctx_.services.groups().post(groupId_, ctx_.me(), input_.text());
    if (!r) {
        ctx_.nav.toast(r.message(), ToastKind::Error);
        return;
    }
    input_.clear();
    input_.requestFocus();
    ctx_.nav.refreshAll();
}

void GroupScreen::refresh() {
    list_.clear();
    Group* g = ctx_.services.groups().find(groupId_);
    if (!g) {
        ctx_.nav.pop();
        return;
    }
    member_ = g->isMember(ctx_.me());
    list_.add(std::make_unique<Label>(g->course().empty() ? "Study group" : "Course: " + g->course(), LabelStyle::Subtle));
    list_.add(std::make_unique<Label>("Board", LabelStyle::Heading));
    if (g->board().empty()) list_.add(std::make_unique<EmptyState>("No messages yet.", Icon::Chat));
    const bool canModerate = member_ && g->permissionsOf(ctx_.me()).canDeleteMessages();
    for (std::size_t i = 0; i < g->board().size(); ++i) {
        if (canModerate) {
            list_.add(std::make_unique<BoardLine>(g->board()[i], [this, i] {
                ctx_.nav.confirm("Delete message", "Remove this message from the board?", "Delete", true, [this, i] {
                    Result r = ctx_.services.groups().deleteMessage(groupId_, ctx_.me(), i);
                    ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
                    ctx_.nav.refreshAll();
                });
            }), Style::kPad);
        } else {
            list_.add(std::make_unique<Label>(g->board()[i]), Style::kPad);
        }
    }
    if (canModerate) list_.add(std::make_unique<Label>("Tap a message to delete it.", LabelStyle::Subtle));
    if (!member_) list_.add(std::make_unique<Label>("Join the group to post on the board.", LabelStyle::Subtle));
    list_.add(std::make_unique<Label>("Members (" + std::to_string(g->members().size()) + ")", LabelStyle::Heading));
    for (int id : g->members())
        if (ctx_.services.users().byId(id) && !ctx_.services.follows().blockedEither(ctx_.me(), id)) {
            RoleType role = g->roleOf(id);
            auto row = std::make_unique<UserRow>(ctx_, id, std::vector<RowAction>{}, [this, id] { openMemberMenu(id); });
            if (role != RoleType::Member) row->setTag(GroupRole::of(role).name());
            list_.add(std::move(row));
        }
    list_.add(std::make_unique<Spacer>(12));
}

// Tapping a member: view the profile, and (depending on your role) manage them.
void GroupScreen::openMemberMenu(int userId) {
    Group* g = ctx_.services.groups().find(groupId_);
    if (!g) return;
    const int me = ctx_.me();
    std::vector<MenuItem> items;
    items.push_back({"View profile", false, [this, userId] { ScreenFactory::openProfile(ctx_, userId); }});
    if (member_ && userId != me) {
        const GroupRole& mine = g->permissionsOf(me);
        RoleType theirs = g->roleOf(userId);
        auto report = [this](const Result& r) {
            ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
            ctx_.nav.refreshAll();
        };
        if (mine.canPromote() && theirs == RoleType::Member)
            items.push_back({"Make moderator", false, [this, userId, report] { report(ctx_.services.groups().setModerator(groupId_, ctx_.me(), userId, true)); }});
        if (mine.canPromote() && theirs == RoleType::Moderator)
            items.push_back({"Remove as moderator", false, [this, userId, report] { report(ctx_.services.groups().setModerator(groupId_, ctx_.me(), userId, false)); }});
        if (mine.canRemove(theirs))
            items.push_back({"Remove from group", true, [this, userId, report] { report(ctx_.services.groups().removeMember(groupId_, ctx_.me(), userId)); }});
    }
    ctx_.nav.menu(ctx_.services.users().nameOf(userId) + " - " + GroupRole::of(g->roleOf(userId)).name(), std::move(items));
}

void GroupScreen::update(InputState& in) {
    float bar = member_ ? kInputBar : 0;
    list_.setBounds(Rect{area_.x, area_.y, area_.w, area_.h - bar});
    list_.update(in);
    if (member_) {
        input_.setBounds(Rect{area_.x + Style::kPad, area_.bottom() - kInputBar + 10, area_.w - 2 * Style::kPad - 76, Style::kFieldHeight});
        sendButton_.setBounds(Rect{area_.right() - Style::kPad - 68, area_.bottom() - kInputBar + 10, 68, Style::kFieldHeight});
        input_.update(in);
        sendButton_.update(in);
    }
}

void GroupScreen::draw() const {
    Theme& t = Theme::instance();
    Gfx::fillRect(area_, t.background());
    list_.draw();
    if (member_) {
        Rect bar{area_.x, area_.bottom() - kInputBar, area_.w, kInputBar};
        Gfx::fillRect(bar, t.surface());
        Gfx::line(bar.x, bar.y, bar.right(), bar.y, 1, t.border());
        input_.draw();
        sendButton_.draw();
    }
}
