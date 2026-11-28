#include "ui/InputState.h"

#include <cmath>

#include "core/TextUtil.h"
#include "raylib.h"

void InputState::poll() {
    endFrame();
    cursor_ = Cursor::Arrow;
    tip_.clear();
    Vector2 m = GetMousePosition();
    mx = m.x;
    my = m.y;
    pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    released = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
    down = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    if (!down) dragCaptured_ = false;
    if (pressed) {
        pressX_ = mx;
        pressY_ = my;
        dragged_ = false;
    }
    if (down && !pressed) {
        dragDx = mx - prevX_;
        dragDy = my - prevY_;
        if (std::fabs(my - pressY_) > 8 || std::fabs(mx - pressX_) > 8) dragged_ = true;
    }
    prevX_ = mx;
    prevY_ = my;
    wheel = GetMouseWheelMove();

    ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL) || IsKeyDown(KEY_LEFT_SUPER) ||
           IsKeyDown(KEY_RIGHT_SUPER);
    for (int c = GetCharPressed(); c > 0; c = GetCharPressed())
        if (!ctrl && c >= 32 && c != 127) typed += TextUtil::codepointToUtf8(c);
    enter = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
    escape = IsKeyPressed(KEY_ESCAPE);
    backspace = IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE);
    tab = IsKeyPressed(KEY_TAB);
    f1 = IsKeyPressed(KEY_F1);
    f5 = IsKeyPressed(KEY_F5);
    f11 = IsKeyPressed(KEY_F11);
    ctrlN = ctrl && IsKeyPressed(KEY_N);
    ctrlD = ctrl && IsKeyPressed(KEY_D);
    ctrlV = ctrl && IsKeyPressed(KEY_V);
    if (ctrlV) {
        const char* t = GetClipboardText();
        pasted = t ? t : "";
    }
    if (ctrl)
        for (int d = 1; d <= 5; ++d)
            if (IsKeyPressed(KEY_ONE + d - 1)) ctrlDigit = d;
    if (IsFileDropped()) {
        FilePathList files = LoadDroppedFiles();
        for (unsigned i = 0; i < files.count; ++i) dropped.push_back(files.paths[i]);
        UnloadDroppedFiles(files);
    }
}

void InputState::endFrame() {
    pressed = released = false;
    wheel = 0;
    dragDy = 0;
    dragDx = 0;
    typed.clear();
    pasted.clear();
    enter = escape = backspace = tab = ctrlV = f1 = f5 = f11 = ctrlN = ctrlD = false;
    ctrlDigit = 0;
    dropped.clear();
    consumed_ = false;
    hasClip_ = false;
}

bool InputState::hover(const Rect& r) const { return r.contains(mx, my) && inClip(mx, my); }

void InputState::requestTooltip(const Rect& r, const std::string& text) {
    if (text.empty() || !hover(r)) return;
    tip_ = text;
    tipRect_ = r;
}

bool InputState::clickIn(const Rect& r) {
    if (r.contains(mx, my) && inClip(mx, my)) requestCursor(Cursor::Hand);   // anything clickable shows the hand
    if (!released || consumed_ || dragged_) return false;
    if (!r.contains(pressX_, pressY_) || !r.contains(mx, my)) return false;
    if (!inClip(pressX_, pressY_) || !inClip(mx, my)) return false;
    consumed_ = true;
    return true;
}

bool InputState::pressingIn(const Rect& r) const {
    return down && !dragged_ && r.contains(pressX_, pressY_) && r.contains(mx, my) && inClip(mx, my);
}

void InputState::simulateClick(float x, float y) {
    mx = pressX_ = x;
    my = pressY_ = y;
    dragged_ = false;
    consumed_ = false;
    pressed = true;
    released = true;
    down = false;
}
