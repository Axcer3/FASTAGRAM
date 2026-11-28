#pragma once
#include <functional>
#include <string>
#include <vector>

#include "ui/AppContext.h"
#include "ui/Gfx.h"
#include "ui/InputState.h"
#include "ui/Rect.h"

// An icon button on the right side of the top bar.
struct BarAction {
    Icon icon;
    std::function<void()> action;
    int badge = 0;
};

// One full-window page. The ScreenManager draws the top bar (back arrow, title, actions)
// and hands the rest of the column to frame(). Subclasses fill refresh() (rebuild
// lists from the services) and update()/draw().
class Screen {
public:
    explicit Screen(AppContext& ctx) : ctx_(ctx) {}
    virtual ~Screen() = default;

    virtual std::string title() const = 0;
    virtual bool showBar() const { return true; }
    virtual bool showBack() const { return true; }
    virtual std::vector<BarAction> barActions() { return {}; }

    virtual void markDirty() { dirty_ = true; }
    virtual void onEnter() { dirty_ = true; }          // shown (again): reload data
    virtual bool handleBack() { return false; }        // Esc / back arrow; return true if consumed
    virtual void selectTab(int /*index*/) {}           // only the main window reacts

    // Called once per frame by the manager.
    virtual void frame(InputState& in, const Rect& area);
    virtual void draw() const = 0;

protected:
    virtual void refresh() {}
    virtual void update(InputState& in) = 0;

    AppContext& ctx_;
    Rect area_;
    bool dirty_ = true;
};
