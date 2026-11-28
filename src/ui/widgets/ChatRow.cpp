#include "ui/widgets/ChatRow.h"

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"

ChatRow::ChatRow(AppContext& ctx, int otherId, std::string lastText, std::string lastTime, int unread, bool request)
    : ctx_(ctx), otherId_(otherId), lastText_(std::move(lastText)), lastTime_(std::move(lastTime)), unread_(unread), request_(request) {}

void ChatRow::update(InputState& in) {
    if (in.clickIn(bounds_)) ScreenFactory::openChat(ctx_, otherId_);
}

void ChatRow::draw() const {
    Theme& t = Theme::instance();
    Account* a = ctx_.services.users().byId(otherId_);
    Gfx::fillRect(bounds_, t.surface());
    Gfx::line(bounds_.x + 72, bounds_.bottom() - 1, bounds_.right(), bounds_.bottom() - 1, 1, t.border());
    Gfx::avatar(bounds_.x + Style::kPad + 24, bounds_.cy(), 24, a ? a->avatarSeed() : 0, a ? a->displayName() : "?");
    float tx = bounds_.x + Style::kPad + 62;
    float w = bounds_.right() - Style::kPad - tx - 54;
    bool unread = unread_ > 0;
    Gfx::textIn(Rect{tx, bounds_.y + 12, w, 22}, a ? a->displayName() : "[deleted]", Style::kFont, t.text(), Align::Left, true);
    Gfx::textIn(Rect{tx, bounds_.y + 38, w, 20}, (request_ ? "Request: " : "") + lastText_, Style::kFontSmall + 1,
                unread ? t.text() : t.subtext(), Align::Left, unread);
    Gfx::textIn(Rect{bounds_.right() - Style::kPad - 50, bounds_.y + 12, 50, 20}, lastTime_, Style::kFontSmall, t.subtext(), Align::Right);
    if (unread && !ctx_.calm()) Gfx::badge(bounds_.right() - Style::kPad - 12, bounds_.y + 46, unread_, t.accent());
    else if (unread) Gfx::circle(bounds_.right() - Style::kPad - 8, bounds_.y + 46, 5, t.accent());
}
