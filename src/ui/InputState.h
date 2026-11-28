#pragma once
#include <string>
#include <vector>

#include "ui/Rect.h"

// One frame of keyboard and mouse input. poll() fills it from raylib; the public
// fields can also be set directly, which is how the headless tests drive the UI.
// Clicks are "release inside the same rectangle that the press started in, without
// dragging", and a click can be claimed by only one widget per frame.
// Which mouse pointer the controls under the mouse want (a later, "stronger" request wins).
enum class Cursor { Arrow = 0, Hand = 1, Text = 2 };

class InputState {
public:
    // --- mouse -----------------------------------------------------------------
    float mx = 0, my = 0;
    bool pressed = false, released = false, down = false;
    float wheel = 0;       // scroll wheel steps this frame
    float dragDy = 0;      // vertical movement of a held button this frame
    float dragDx = 0;      // horizontal movement of a held button this frame

    // --- keyboard --------------------------------------------------------------
    std::string typed;     // text typed this frame (UTF-8)
    bool enter = false, escape = false, backspace = false, tab = false, ctrl = false;
    bool ctrlV = false, f1 = false, f5 = false, f11 = false, ctrlN = false, ctrlD = false;
    int ctrlDigit = 0;     // Ctrl+1..5
    std::string pasted;    // clipboard text when ctrlV is set
    std::vector<std::string> dropped;  // files dropped on the window this frame

    void poll();           // read the real devices (called once per frame)
    void endFrame();       // clear one-frame flags

    // --- queries ---------------------------------------------------------------
    bool hover(const Rect& r) const;
    bool clickIn(const Rect& r);       // claims the click
    bool pressingIn(const Rect& r) const;
    bool dragging() const { return dragged_; }
    bool pressStartedIn(const Rect& r) const { return down && r.contains(pressX_, pressY_); }

    // Widgets inside a scrolling list only react to the visible part.
    void setClip(const Rect& r) { clip_ = r; hasClip_ = true; }
    void clearClip() { hasClip_ = false; }

    // --- keyboard focus (one text field at a time) -----------------------------
    void setFocus(const void* owner) { focus_ = owner; }
    bool hasFocus(const void* owner) const { return focus_ == owner && owner != nullptr; }
    void clearFocus() { focus_ = nullptr; }
    bool anyFocus() const { return focus_ != nullptr; }

    // --- shared hover behaviour -------------------------------------------------
    // Every clickable control asks for the hand pointer through clickIn(); text boxes ask for the
    // text pointer; any widget can attach a tooltip. The ScreenManager applies the result once a frame.
    void requestCursor(Cursor c) { if (static_cast<int>(c) > static_cast<int>(cursor_)) cursor_ = c; }
    Cursor cursor() const { return cursor_; }
    void requestTooltip(const Rect& r, const std::string& text);   // used only while the mouse is inside r
    const std::string& tooltip() const { return tip_; }
    const Rect& tooltipRect() const { return tipRect_; }

    // A control that is being dragged (a slider) stops the surrounding list from scrolling.
    void captureDrag() { dragCaptured_ = true; }
    bool dragCaptured() const { return dragCaptured_; }

    // For tests: simulate a click at a point.
    void simulateClick(float x, float y);

private:
    bool inClip(float x, float y) const { return !hasClip_ || clip_.contains(x, y); }
    float pressX_ = 0, pressY_ = 0, prevX_ = 0, prevY_ = 0;
    bool dragged_ = false;
    bool consumed_ = false;
    Rect clip_;
    bool hasClip_ = false;
    const void* focus_ = nullptr;
    Cursor cursor_ = Cursor::Arrow;
    std::string tip_;
    Rect tipRect_;
    bool dragCaptured_ = false;
};
