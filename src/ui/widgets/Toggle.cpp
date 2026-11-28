#include "ui/widgets/Toggle.h"

#include "ui/Gfx.h"
#include "ui/Style.h"

Toggle::Toggle(std::string label, bool value, std::function<void(bool)> onChange, std::string hint)
    : label_(std::move(label)), hint_(std::move(hint)), value_(value), onChange_(std::move(onChange)) {}

void Toggle::update(InputState& in) {
    trackHover(in, Cursor::Hand);
    if (enabled_ && in.clickIn(bounds_)) {
        value_ = !value_;
        if (onChange_) onChange_(value_);
    }
}

void Toggle::draw() const {
    Theme& t = Theme::instance();
    float pad = Style::kPad;
    float textW = bounds_.w - 2 * pad - 60;
    if (hint_.empty()) {
        Gfx::textIn(Rect{bounds_.x + pad, bounds_.y, textW, bounds_.h}, label_, Style::kFont, t.text());
    } else {
        Gfx::textIn(Rect{bounds_.x + pad, bounds_.y + 8, textW, 22}, label_, Style::kFont, t.text());
        Gfx::textIn(Rect{bounds_.x + pad, bounds_.y + 32, textW, 20}, hint_, Style::kFontSmall, t.subtext());
    }
    Rect sw{bounds_.right() - pad - 46, bounds_.cy() - 13, 46, 26};
    Gfx::fillRound(sw, 13, value_ ? t.accent() : t.border());
    Gfx::circle(value_ ? sw.right() - 13 : sw.x + 13, sw.cy(), 10, Rgba{255, 255, 255, 255});
}
