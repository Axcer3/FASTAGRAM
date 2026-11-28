#include "ui/widgets/Button.h"

#include "ui/Style.h"

Button::Button(std::string label, std::function<void()> onClick, ButtonStyle style)
    : label_(std::move(label)), onClick_(std::move(onClick)), style_(style), height_(Style::kButtonHeight) {}

float Button::preferredHeight(float) const { return height_; }

void Button::update(InputState& in) {
    trackHover(in, Cursor::Hand);
    pressed_ = enabled_ && in.pressingIn(bounds_);
    hover_ = enabled_ && in.hover(bounds_);
    if (enabled_ && in.clickIn(bounds_) && onClick_) onClick_();
}

void Button::draw() const {
    Theme& t = Theme::instance();
    Rgba bg{}, fg{};
    switch (style_) {
        case ButtonStyle::Primary: bg = t.accent(); fg = t.accentText(); break;
        case ButtonStyle::Secondary: bg = t.surfaceAlt(); fg = t.text(); break;
        case ButtonStyle::Danger: bg = t.danger(); fg = Rgba{255, 255, 255, 255}; break;
        case ButtonStyle::Text: bg = Rgba{0, 0, 0, 0}; fg = t.accent(); break;
    }
    if (!enabled_) {
        bg = t.surfaceAlt();
        fg = t.subtext();
    } else if (pressed_) {
        bg = Theme::mix(bg, Rgba{0, 0, 0, 255}, 0.2f);
    } else if (hover_ && style_ != ButtonStyle::Text) {
        bg = Theme::mix(bg, Rgba{255, 255, 255, 255}, 0.12f);
    }
    if (style_ != ButtonStyle::Text || pressed_) Gfx::fillRound(bounds_, Style::kRadius, bg);
    Gfx::textIn(bounds_.inset(6, 0), label_, Style::kFont, fg, Align::Center, style_ != ButtonStyle::Text || true);
}
