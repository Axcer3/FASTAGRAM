#pragma once
#include <memory>
#include <vector>

#include "ui/widgets/Widget.h"

// Vertical stack of widgets with wheel and drag scrolling (composition: it owns its children).
// Children are laid out each frame from their preferredHeight(width). Only the visible
// ones receive input and are drawn; the scissor clips the one that straddles an edge.
class ListView : public Widget {
public:
    void clear();
    void add(std::unique_ptr<Widget> w, float sideMargin = 0);
    std::size_t count() const { return items_.size(); }

    ListView& setGap(float g) { gap_ = g; return *this; }
    ListView& setPadding(float top, float bottom) { padTop_ = top; padBottom_ = bottom; return *this; }
    void scrollToTop() { scroll_ = 0; }
    void scrollToBottom() { stickBottom_ = true; }
    float scroll() const { return scroll_; }
    float contentHeight() const { return contentH_; }

    void update(InputState& input) override;
    void draw() const override;

private:
    struct Entry {
        std::unique_ptr<Widget> widget;
        float margin;
    };
    void layout();
    void clampScroll();

    std::vector<Entry> items_;
    float scroll_ = 0;
    float contentH_ = 0;
    float gap_ = 0, padTop_ = 0, padBottom_ = 0;
    bool stickBottom_ = false;
};
