#pragma once
#include <string>

#include "ui/InputState.h"
#include "ui/Rect.h"

// Base of everything that is drawn inside a screen. A container (ListView) sets the
// bounds each frame from preferredHeight(); the widget then draws inside its bounds.
//
// Rule: callbacks fired from update() must not change the list that owns the widget.
// They call Navigator::refreshAll() instead, and the screen rebuilds on the next frame.
class Widget {
public:
    virtual ~Widget() = default;

    void setBounds(const Rect& r) { bounds_ = r; }
    const Rect& bounds() const { return bounds_; }
    void setEnabled(bool e) { enabled_ = e; }
    bool enabled() const { return enabled_; }

    // Tooltip text shown after the mouse rests on the widget (shared behaviour for every widget).
    Widget& setTooltip(const std::string& t) { tooltip_ = t; return *this; }
    const std::string& tooltip() const { return tooltip_; }

    virtual float preferredHeight(float /*width*/) const { return bounds_.h; }
    virtual void update(InputState& /*input*/) {}
    // Called by widgets at the start of update(): registers the tooltip and the pointer shape.
    void trackHover(InputState& input, Cursor cursor = Cursor::Arrow) const {
        if (!enabled_ || !input.hover(bounds_)) return;
        input.requestCursor(cursor);
        input.requestTooltip(bounds_, tooltip_);
    }
    virtual void draw() const = 0;

protected:
    Rect bounds_;
    bool enabled_ = true;
    std::string tooltip_;
};
