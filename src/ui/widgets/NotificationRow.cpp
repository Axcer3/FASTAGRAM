#include "ui/widgets/NotificationRow.h"

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"

namespace {
Icon iconFor(const std::string& tag) {
    if (tag == "LIKE") return Icon::HeartFilled;
    if (tag == "COMMENT" || tag == "MENTION") return Icon::Comment;
    if (tag == "MESSAGE") return Icon::Send;
    return Icon::User;
}
}  // namespace

NotificationRow::NotificationRow(AppContext& ctx, int notificationId) : ctx_(ctx), id_(notificationId) {
    int actor = 0;
    if (Notification* n = note()) actor = n->actorId();
    accept_ = std::make_unique<Button>("Accept", [this, actor] {
        Result r = ctx_.services.follows().accept(ctx_.me(), actor);
        ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
        ctx_.nav.refreshAll();
    });
    decline_ = std::make_unique<Button>("Decline", [this, actor] {
        Result r = ctx_.services.follows().decline(ctx_.me(), actor);
        ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
        ctx_.nav.refreshAll();
    }, ButtonStyle::Secondary);
}

bool NotificationRow::isRequest(const Notification& n) const {
    return n.tag() == "REQUEST" && ctx_.services.follows().hasRequested(n.actorId(), ctx_.me());
}

float NotificationRow::preferredHeight(float width) const {
    Notification* n = note();
    if (!n) return 0;
    float lines = static_cast<float>(Gfx::wrap(ctx_.services.notifications().describe(*n), Style::kFont, width - 2 * Style::kPad - 64).size());
    float h = 22 + lines * Gfx::lineHeight(Style::kFont) + 22;
    return h + (isRequest(*n) ? 48.f : 0.f);
}

void NotificationRow::update(InputState& in) {
    Notification* n = note();
    if (!n) return;
    if (isRequest(*n)) {
        float y = bounds_.bottom() - 46;
        accept_->setBounds(Rect{bounds_.x + Style::kPad + 52, y, 100, 36});
        decline_->setBounds(Rect{bounds_.x + Style::kPad + 160, y, 100, 36});
        accept_->update(in);
        decline_->update(in);
    }
    if (in.clickIn(bounds_)) {
        int id = id_, target = n->targetId();
        NotificationTarget kind = n->target();
        ctx_.services.notifications().markRead(id);
        switch (kind) {
            case NotificationTarget::Post: ScreenFactory::openPost(ctx_, target); break;
            case NotificationTarget::Profile: ScreenFactory::openProfile(ctx_, target); break;
            case NotificationTarget::Chat: ScreenFactory::openChat(ctx_, target); break;
            case NotificationTarget::None: break;
        }
    }
}

void NotificationRow::draw() const {
    Notification* n = note();
    if (!n) return;
    Theme& t = Theme::instance();
    Gfx::fillRect(bounds_, n->read() ? t.surface() : Theme::mix(t.surface(), t.accent(), 0.10f));
    Gfx::line(bounds_.x + 66, bounds_.bottom() - 1, bounds_.right(), bounds_.bottom() - 1, 1, t.border());
    Account* a = ctx_.services.users().byId(n->actorId());
    float cy = bounds_.y + 34;
    Gfx::avatar(bounds_.x + Style::kPad + 22, cy, 22, a ? a->avatarSeed() : 0, a ? a->displayName() : "?");
    float bx = bounds_.x + Style::kPad + 36, by = cy + 14;
    Gfx::circle(bx, by, 11, n->tag() == "LIKE" ? t.like() : t.accent());
    Gfx::icon(iconFor(n->tag()), Rect{bx - 7, by - 7, 14, 14}, Rgba{255, 255, 255, 255}, 1.5f);

    float tx = bounds_.x + Style::kPad + 58;
    float y = bounds_.y + 12;
    for (const auto& line : Gfx::wrap(ctx_.services.notifications().describe(*n), Style::kFont, bounds_.w - 2 * Style::kPad - 64)) {
        Gfx::text(line, tx, y, Style::kFont, t.text(), !n->read());
        y += Gfx::lineHeight(Style::kFont);
    }
    Gfx::text(n->createdAt().label(), tx, y + 2, Style::kFontSmall, t.subtext());
    if (!n->read() && !ctx_.calm()) Gfx::circle(bounds_.right() - 16, bounds_.y + 18, 5, t.accent());
    if (isRequest(*n)) {
        accept_->draw();
        decline_->draw();
    }
}
