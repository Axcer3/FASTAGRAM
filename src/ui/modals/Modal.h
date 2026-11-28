#pragma once
#include "ui/InputState.h"
#include "ui/Rect.h"

// A layer drawn above the current screen that takes all input until it closes
// (dialog boxes and context menus, T4 and I6).
class Modal {
public:
    virtual ~Modal() = default;

    virtual void update(InputState& input, const Rect& column) = 0;
    virtual void draw(const Rect& column) const = 0;
    bool finished() const { return finished_; }

protected:
    void close() { finished_ = true; }
    static void drawBackdrop();
    static Rect centredCard(const Rect& column, float height);

private:
    bool finished_ = false;
};
