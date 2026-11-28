#include "ui/ToastManager.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/Style.h"

void ToastManager::show(const std::string& message, ToastKind kind) {
    if (message.empty()) return;
    last_ = message;
    toasts_.push_back(Toast{message, kind, 2.8f});
    if (toasts_.size() > 3) toasts_.erase(toasts_.begin());
}

void ToastManager::update(float dt) {
    for (auto& t : toasts_) t.ttl -= dt;
    toasts_.erase(std::remove_if(toasts_.begin(), toasts_.end(), [](const Toast& t) { return t.ttl <= 0; }), toasts_.end());
}

void ToastManager::draw(const Rect& column, float bottomOffset) const {
    Theme& t = Theme::instance();
    float y = column.bottom() - bottomOffset - 16;
    for (auto it = toasts_.rbegin(); it != toasts_.rend(); ++it) {
        float w = std::min(column.w - 32, Gfx::textWidth(it->text, Style::kFont) + 36);
        y -= 42;
        Rgba bg = it->kind == ToastKind::Error ? t.danger() : (it->kind == ToastKind::Success ? t.success() : Rgba{40, 40, 48, 235});
        unsigned char alpha = static_cast<unsigned char>(std::min(1.f, it->ttl / 0.4f) * 255);
        bg.a = std::min<unsigned char>(bg.a, alpha);
        Gfx::fillRound(Rect{column.cx() - w / 2, y, w, 36}, 18, bg);
        Gfx::textIn(Rect{column.cx() - w / 2 + 14, y, w - 28, 36}, it->text, Style::kFont, Rgba{255, 255, 255, alpha}, Align::Center);
        y -= 6;
    }
}
