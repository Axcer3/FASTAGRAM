#include "ui/widgets/UserRow.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"

UserRow::UserRow(AppContext& ctx, int userId, std::vector<RowAction> actions, std::function<void()> onTap)
    : ctx_(ctx), userId_(userId), onTap_(std::move(onTap)) {
    for (auto& a : actions)
        if (!a.label.empty()) buttons_.push_back(std::make_unique<Button>(a.label, a.action, a.style));
}

RowAction UserRow::followAction(AppContext& ctx, int userId) {
    int me = ctx.me();
    if (userId == me) return RowAction{};
    FollowManager& f = ctx.services.follows();
    auto report = [&ctx](const Result& r) {
        if (!r.message().empty()) ctx.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
        ctx.nav.refreshAll();
    };
    if (f.isFollowing(me, userId) || f.hasRequested(me, userId))
        return RowAction{f.isFollowing(me, userId) ? "Following" : "Requested", ButtonStyle::Secondary,
                         [&ctx, userId, report] { report(ctx.services.follows().unfollow(ctx.me(), userId)); }};
    return RowAction{"Follow", ButtonStyle::Primary, [&ctx, userId, report] { report(ctx.services.follows().follow(ctx.me(), userId)); }};
}

void UserRow::placeButtons() {
    float x = bounds_.right() - Style::kPad;
    for (auto it = buttons_.rbegin(); it != buttons_.rend(); ++it) {
        float w = std::max(82.f, Gfx::textWidth((*it)->label(), Style::kFont) + 28);
        x -= w;
        (*it)->setBounds(Rect{x, bounds_.cy() - 17, w, 34});
        x -= 8;
    }
}

void UserRow::update(InputState& in) {
    placeButtons();
    for (auto& b : buttons_) b->update(in);
    if (in.clickIn(bounds_)) {
        if (onTap_) onTap_();
        else ScreenFactory::openProfile(ctx_, userId_);
    }
}

void UserRow::draw() const {
    Account* a = ctx_.services.users().byId(userId_);
    Theme& t = Theme::instance();
    Gfx::fillRect(bounds_, t.surface());
    Gfx::line(bounds_.x + 70, bounds_.bottom() - 1, bounds_.right(), bounds_.bottom() - 1, 1, t.border());
    if (!a) {
        Gfx::textIn(bounds_.inset(Style::kPad, 0), "[deleted account]", Style::kFont, t.subtext());
        return;
    }
    Gfx::avatar(bounds_.x + Style::kPad + 22, bounds_.cy(), 22, a->avatarSeed(), a->displayName());
    float textRight = bounds_.right() - Style::kPad;
    for (const auto& b : buttons_) textRight = std::min(textRight, b->bounds().x - 10);
    float tx = bounds_.x + Style::kPad + 56;
    float w = std::max(40.f, textRight - tx);
    float nameW = Gfx::textWidth(a->displayName(), Style::kFont);
    Gfx::textIn(Rect{tx, bounds_.y + 12, w, 22}, a->displayName(), Style::kFont, t.text(), Align::Left, true);
    if (!tag_.empty() && nameW + 70 < w) {
        float tw = Gfx::textWidth(tag_, Style::kFontSmall) + 14;
        Rect pill{tx + nameW + 8, bounds_.y + 14, tw, 18};
        Gfx::fillRound(pill, 9, t.accent());
        Gfx::textIn(pill, tag_, Style::kFontSmall, t.accentText(), Align::Center, true);
    }
    Gfx::textIn(Rect{tx, bounds_.y + 36, w, 20}, "@" + a->username() + "  -  " + a->subtitle(), Style::kFontSmall, t.subtext());
    for (const auto& b : buttons_) b->draw();
}
