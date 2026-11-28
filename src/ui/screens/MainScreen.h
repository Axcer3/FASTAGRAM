#pragma once
#include <array>
#include <memory>

#include "ui/Screen.h"

// The main window after login: top bar (drawn by the manager) and a five-tab bottom bar
// Home, Explore, New Post, Notifications, Profile. Each tab is itself a Screen (composition).
class MainScreen : public Screen {
public:
    explicit MainScreen(AppContext& ctx);

    std::string title() const override;
    bool showBack() const override { return false; }
    std::vector<BarAction> barActions() override;
    void markDirty() override;
    void onEnter() override;
    bool handleBack() override;
    void selectTab(int index) override;

    void frame(InputState& in, const Rect& area) override;
    void draw() const override;

    int currentTab() const { return tab_; }

protected:
    void update(InputState&) override {}

private:
    Rect tabRect(int i) const;
    Rect contentRect() const;

    std::array<std::unique_ptr<Screen>, 5> tabs_;
    int tab_ = 0;
};
