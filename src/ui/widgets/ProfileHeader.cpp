#include "ui/widgets/ProfileHeader.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/RichText.h"
#include "ui/widgets/UserRow.h"

namespace {
constexpr float kBtnH = 36, kBtnGap = 8, kTop = 108;
}

ProfileHeader::ProfileHeader(AppContext& ctx, int userId) : ctx_(ctx), userId_(userId) {
    Services& s = ctx.services;
    Account* a = s.users().byId(userId);
    int me = ctx.me();
    mine_ = userId == me;
    if (!a) return;
    canView_ = s.feed().canViewProfile(*a, me);
    Time now = Time::now();
    int posts = mine_ ? s.posts().publishedCount(userId) : static_cast<int>(s.feed().profile(userId, me).size());
    int followers = s.follows().followerCount(userId);
    stats_ = {Stat{"Posts", posts, false}, Stat{"Followers", followers, canView_}, Stat{"Following", s.follows().followingCount(userId), canView_}};
    badges_ = a->badges(s.posts().publishedCount(userId), followers, now);
    streak_ = a->currentStreak(now);

    if (mine_) {
        addButton("Edit profile", [this] { ScreenFactory::openEditProfile(ctx_); }, ButtonStyle::Secondary, 0);
        addButton("Saved", [this] { ScreenFactory::openSavedPosts(ctx_); }, ButtonStyle::Secondary, 1);
        addButton("Archive", [this] { ScreenFactory::openArchive(ctx_); }, ButtonStyle::Secondary, 1);
        addButton("Drafts", [this] { ScreenFactory::openDrafts(ctx_); }, ButtonStyle::Secondary, 1);
        int requests = static_cast<int>(s.follows().requestsFor(me).size());
        if (requests > 0)
            addButton("Requests (" + std::to_string(requests) + ")", [this] { ScreenFactory::openFollowRequests(ctx_); }, ButtonStyle::Primary, 2);
    } else if (s.follows().isBlocked(me, userId)) {
        addButton("Unblock", [this] {
            Result r = ctx_.services.follows().unblock(ctx_.me(), userId_);
            ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
            ctx_.nav.refreshAll();
        }, ButtonStyle::Primary, 0);
    } else {
        RowAction f = UserRow::followAction(ctx, userId);
        addButton(f.label, f.action, f.style, 0);
        addButton("Message", [this] { ScreenFactory::openChat(ctx_, userId_); }, ButtonStyle::Secondary, 0);
    }
}

void ProfileHeader::addButton(const std::string& label, std::function<void()> fn, ButtonStyle style, int row) {
    buttons_.push_back(std::make_unique<Button>(label, std::move(fn), style));
    rowOf_.push_back(row);
    rows_ = std::max(rows_, row + 1);
}

float ProfileHeader::preferredHeight(float width) const {
    Account* a = ctx_.services.users().byId(userId_);
    if (!a) return 60;
    float h = kTop + 8 + 26 + 22;
    h += a->bio().empty() ? 0.f : RichText::height(a->bio(), width - 2 * Style::kPad, Style::kFont) + 6;
    if (!badges_.empty() || streak_ > 0) h += 34;
    h += static_cast<float>(rows_) * (kBtnH + kBtnGap) + 10;
    return h;
}

Rect ProfileHeader::statRect(std::size_t i) const {
    float x0 = bounds_.x + Style::kPad + 100;
    float w = (bounds_.w - Style::kPad - 100 - Style::kPad) / 3;
    return Rect{x0 + static_cast<float>(i) * w, bounds_.y + 34, w, 50};
}

void ProfileHeader::placeButtons() {
    Account* a = ctx_.services.users().byId(userId_);
    float y = bounds_.bottom() - 10 - static_cast<float>(rows_) * (kBtnH + kBtnGap);
    (void)a;
    for (int row = 0; row < rows_; ++row) {
        int n = static_cast<int>(std::count(rowOf_.begin(), rowOf_.end(), row));
        float w = (bounds_.w - 2 * Style::kPad - kBtnGap * static_cast<float>(n - 1)) / static_cast<float>(n);
        int k = 0;
        for (std::size_t i = 0; i < buttons_.size(); ++i)
            if (rowOf_[i] == row) {
                buttons_[i]->setBounds(Rect{bounds_.x + Style::kPad + static_cast<float>(k) * (w + kBtnGap), y, w, kBtnH});
                ++k;
            }
        y += kBtnH + kBtnGap;
    }
}

void ProfileHeader::update(InputState& in) {
    placeButtons();
    for (auto& b : buttons_) b->update(in);
    for (std::size_t i = 1; i < stats_.size(); ++i)
        if (stats_[i].tappable && in.clickIn(statRect(i))) {
            if (i == 1) ScreenFactory::openFollowers(ctx_, userId_);
            else ScreenFactory::openFollowing(ctx_, userId_);
        }
}

void ProfileHeader::draw() const {
    Account* a = ctx_.services.users().byId(userId_);
    Theme& t = Theme::instance();
    Gfx::fillRect(bounds_, t.surface());
    if (!a) {
        Gfx::textIn(bounds_.inset(Style::kPad, 0), "This account no longer exists.", Style::kFont, t.subtext());
        return;
    }
    Gfx::avatar(bounds_.x + Style::kPad + 40, bounds_.y + 16 + 40, 40, a->avatarSeed(), a->displayName());
    for (std::size_t i = 0; i < stats_.size(); ++i) {
        Rect r = statRect(i);
        Gfx::textIn(Rect{r.x, r.y, r.w, 26}, std::to_string(stats_[i].value), Style::kFontLarge, t.text(), Align::Center, true);
        Gfx::textIn(Rect{r.x, r.y + 26, r.w, 20}, stats_[i].label, Style::kFontSmall + 1, t.subtext(), Align::Center);
    }
    float y = bounds_.y + kTop + 8;
    Gfx::text(a->displayName(), bounds_.x + Style::kPad, y, Style::kFontLarge, t.text(), true);
    if (a->isPrivate()) Gfx::icon(Icon::Lock, Rect{bounds_.x + Style::kPad + Gfx::textWidth(a->displayName(), Style::kFontLarge) + 10, y + 1, 20, 20}, t.subtext(), 1.8f);
    y += 26;
    Gfx::text("@" + a->username() + "  -  " + a->subtitle(), bounds_.x + Style::kPad, y, Style::kFontSmall + 1, t.subtext());
    y += 22;
    if (!a->bio().empty()) {
        RichText::draw(a->bio(), bounds_.x + Style::kPad, y, bounds_.w - 2 * Style::kPad, Style::kFont, t.text(), t.accent());
        y += RichText::height(a->bio(), bounds_.w - 2 * Style::kPad, Style::kFont) + 6;
    }
    if (!badges_.empty() || streak_ > 0) {
        float x = bounds_.x + Style::kPad;
        for (const auto& b : badges_) {
            float w = Gfx::textWidth(b, Style::kFontSmall) + 18;
            if (x + w > bounds_.right() - Style::kPad) break;
            Gfx::fillRound(Rect{x, y + 2, w, 24}, 12, Theme::withAlpha(t.accent(), 40));
            Gfx::textIn(Rect{x, y + 2, w, 24}, b, Style::kFontSmall, t.accent(), Align::Center, true);
            x += w + 6;
        }
    }
    for (const auto& b : buttons_) b->draw();
}
