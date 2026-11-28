#include "ui/Screen.h"

void Screen::frame(InputState& in, const Rect& area) {
    area_ = area;
    if (dirty_) {
        dirty_ = false;
        refresh();
    }
    update(in);
}
