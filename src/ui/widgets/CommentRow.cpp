#include "ui/widgets/CommentRow.h"

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/RichText.h"

namespace {
constexpr float kSize = 15;
}

CommentRow::CommentRow(AppContext& ctx, int commentId, int depth, int replyCount, bool collapsed,
                       std::function<void(int)> onReply, std::function<void(int)> onToggleReplies)
    : ctx_(ctx), commentId_(commentId), depth_(depth), replyCount_(replyCount), collapsed_(collapsed),
      onReply_(std::move(onReply)), onToggle_(std::move(onToggleReplies)) {}

std::string CommentRow::toggleLabel() const {
    if (collapsed_) return "View " + std::to_string(replyCount_) + (replyCount_ == 1 ? " reply" : " replies");
    return "Hide replies";
}

CommentRow::Geometry CommentRow::geometry(const Rect& b, const Comment& c) const {
    Geometry g;
    float pad = Style::kPad;
    g.indent = static_cast<float>(depth_ < 4 ? depth_ : 4) * 26.f;   // deeper replies stop indenting so text stays readable
    g.textX = b.x + pad + g.indent + 40;
    g.textW = b.right() - pad - 40 - g.textX;
    g.textY = b.y + 28;
    float textH = RichText::height(c.text(), g.textW, kSize);
    g.metaY = g.textY + textH + 2;
    g.avatar = Rect{b.x + pad + g.indent, b.y + 8, 32, 32};
    g.heart = Rect{b.right() - pad - 32, b.y + 10, 32, 32};
    float rx = g.textX + (c.likeCount() > 0 && !ctx_.calm() ? Gfx::textWidth(std::to_string(c.likeCount()) + " likes", Style::kFontSmall) + 14 : 0);
    g.reply = Rect{rx, g.metaY - 4, Gfx::textWidth("Reply", Style::kFontSmall) + 12, 26};
    float tx = g.reply.right() + 4;
    g.toggle = replyCount_ > 0 ? Rect{tx, g.metaY - 4, Gfx::textWidth(toggleLabel(), Style::kFontSmall) + 12, 26} : Rect{};
    g.body = Rect{b.x, b.y, b.w, g.metaY + 26 - b.y};
    return g;
}

float CommentRow::preferredHeight(float width) const {
    Comment* c = comment();
    if (!c) return 0;
    return geometry(Rect{0, 0, width, 0}, *c).body.h + 4;
}

void CommentRow::openMenu(const Comment& c) {
    int id = c.id();
    int me = ctx_.me();
    Post* post = ctx_.services.posts().find(c.postId());
    std::vector<MenuItem> items;
    items.push_back({"Reply", false, [this, id] { if (onReply_) onReply_(id); }});
    items.push_back({c.likedBy(me) ? "Unlike" : "Like", false, [this, id] { ctx_.services.comments().toggleLike(id, ctx_.me()); }});
    Account* meAcc = ctx_.meAccount();
    if (meAcc && meAcc->canDeleteComment(c.authorId(), post ? post->authorId() : 0))
        items.push_back({"Delete comment", true, [this, id] {
            Result r = ctx_.services.comments().remove(id, ctx_.me());
            ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
            ctx_.nav.refreshAll();
        }});
    if (c.authorId() != me)
        items.push_back({"Report comment", true, [this, id] {
            Result r = ctx_.services.reports().report(ctx_.me(), "comment", id, "reported");
            ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
        }});
    ctx_.nav.menu("Comment", std::move(items));
}

void CommentRow::update(InputState& in) {
    Comment* c = comment();
    if (!c) return;
    Geometry g = geometry(bounds_, *c);
    if (in.clickIn(g.heart)) {
        ctx_.services.comments().toggleLike(commentId_, ctx_.me());
        return;
    }
    if (in.clickIn(g.reply)) {
        if (onReply_) onReply_(commentId_);
        return;
    }
    if (replyCount_ > 0 && in.clickIn(g.toggle)) {
        if (onToggle_) onToggle_(commentId_);
        return;
    }
    if (in.clickIn(g.avatar)) return ScreenFactory::openProfile(ctx_, c->authorId());
    std::string link = RichText::linkAt(c->text(), g.textX, g.textY, g.textW, kSize, in.mx, in.my);
    if (!link.empty() && in.clickIn(Rect{g.textX, g.textY, g.textW, g.metaY - g.textY})) return ScreenFactory::openLink(ctx_, link);
    if (in.clickIn(g.body)) openMenu(*c);
}

void CommentRow::draw() const {
    Comment* c = comment();
    if (!c) return;
    Theme& t = Theme::instance();
    Geometry g = geometry(bounds_, *c);
    Gfx::fillRect(bounds_, t.surface());
    Account* a = ctx_.services.users().byId(c->authorId());
    Gfx::avatar(g.avatar.cx(), g.avatar.cy(), 16, a ? a->avatarSeed() : 0, a ? a->displayName() : "?");
    Gfx::text(a ? a->displayName() : "[deleted]", g.textX, bounds_.y + 8, Style::kFontSmall + 1, t.text(), true);
    Gfx::text(c->createdAt().label(), g.textX + Gfx::textWidth(a ? a->displayName() : "[deleted]", Style::kFontSmall + 1) + 10,
              bounds_.y + 9, Style::kFontSmall, t.subtext());
    RichText::draw(c->text(), g.textX, g.textY, g.textW, kSize, t.text(), t.accent());
    if (c->likeCount() > 0 && !ctx_.calm())
        Gfx::text(std::to_string(c->likeCount()) + " likes", g.textX, g.metaY, Style::kFontSmall, t.subtext());
    Gfx::text("Reply", g.reply.x + 6, g.metaY, Style::kFontSmall, t.subtext(), true);
    if (replyCount_ > 0) Gfx::text(toggleLabel(), g.toggle.x + 6, g.metaY, Style::kFontSmall, t.accent(), true);
    if (depth_ > 0)  // thin guide line so it is clear which comment a reply belongs to
        Gfx::line(g.avatar.x - 10, bounds_.y + 4, g.avatar.x - 10, bounds_.bottom() - 4, 2, t.border());
    bool liked = c->likedBy(ctx_.me());
    Gfx::icon(liked ? Icon::HeartFilled : Icon::Heart, Rect{g.heart.x + 8, g.heart.y + 8, 16, 16}, liked ? t.like() : t.subtext(), 1.6f);
}
