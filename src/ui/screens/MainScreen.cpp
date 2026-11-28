#include "ui/screens/MainScreen.h"

#include "ui/Style.h"
#include "ui/screens/CreatePostScreen.h"
#include "ui/screens/ExploreScreen.h"
#include "ui/screens/HomeScreen.h"
#include "ui/screens/NotificationsScreen.h"
#include "ui/screens/ProfileScreen.h"

MainScreen::MainScreen(AppContext& ctx) : Screen(ctx) {
    tabs_[0] = std::make_unique<HomeScreen>(ctx);
    tabs_[1] = std::make_unique<ExploreScreen>(ctx);
    tabs_[2] = std::make_unique<CreatePostScreen>(ctx);
    tabs_[3] = std::make_unique<NotificationsScreen>(ctx);
    tabs_[4] = std::make_unique<ProfileScreen>(ctx, 0);  // 0 = whoever is logged in
}

std::string MainScreen::title() const { return tabs_[static_cast<std::size_t>(tab_)]->title(); }

std::vector<BarAction> MainScreen::barActions() { return tabs_[static_cast<std::size_t>(tab_)]->barActions(); }

void MainScreen::markDirty() {
    Screen::markDirty();
    for (auto& t : tabs_) t->markDirty();
}

void MainScreen::onEnter() {
    Screen::onEnter();
    tabs_[static_cast<std::size_t>(tab_)]->onEnter();
}

bool MainScreen::handleBack() {
    if (tab_ != 0) {
        selectTab(0);
        return true;
    }
    return false;
}

void MainScreen::selectTab(int index) {
    if (index < 0 || index > 4) return;
    tab_ = index;
    tabs_[static_cast<std::size_t>(tab_)]->onEnter();
}

Rect MainScreen::tabRect(int i) const {
    float w = area_.w / 5;
    return Rect{area_.x + w * static_cast<float>(i), area_.bottom() - Style::kTabBarHeight, w, Style::kTabBarHeight};
}

Rect MainScreen::contentRect() const {
    return Rect{area_.x, area_.y, area_.w, area_.h - Style::kTabBarHeight};
}

void MainScreen::frame(InputState& in, const Rect& area) {
    area_ = area;
    static const char* const tabNames[5] = {"Home", "Explore", "New post", "Notifications", "Profile"};
    for (int i = 0; i < 5; ++i) {
        in.requestTooltip(tabRect(i), tabNames[i]);
        if (in.clickIn(tabRect(i))) {
            if (i == tab_) tabs_[static_cast<std::size_t>(i)]->markDirty();  // tapping the active tab refreshes it
            selectTab(i);
        }
    }
    tabs_[static_cast<std::size_t>(tab_)]->frame(in, contentRect());
}

void MainScreen::draw() const {
    tabs_[static_cast<std::size_t>(tab_)]->draw();
    Theme& t = Theme::instance();
    Rect bar{area_.x, area_.bottom() - Style::kTabBarHeight, area_.w, Style::kTabBarHeight};
    Gfx::fillRect(bar, t.surface());
    Gfx::line(bar.x, bar.y, bar.right(), bar.y, 1, t.border());
    static const Icon icons[5] = {Icon::Home, Icon::Search, Icon::Plus, Icon::Bell, Icon::User};
    int unread = ctx_.calm() ? 0 : ctx_.services.notifications().unreadCount(ctx_.me());
    for (int i = 0; i < 5; ++i) {
        Rect r = tabRect(i);
        bool on = i == tab_;
        Gfx::icon(icons[i], Rect{r.cx() - 13, r.y + 14, 26, 26}, on ? t.accent() : t.subtext(), on ? 2.6f : 2.f);
        if (on) Gfx::fillRound(Rect{r.cx() - 12, r.bottom() - 6, 24, 3}, 1.5f, t.accent());
        if (i == 3) Gfx::badge(r.cx() + 14, r.y + 14, unread, t.like());
    }
}
