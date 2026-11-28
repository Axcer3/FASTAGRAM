#include "ui/widgets/Label.h"

#include "ui/Style.h"

Label::Label(std::string text, LabelStyle style, Align align)
    : text_(std::move(text)), style_(style), align_(align) {}

float Label::size() const {
    switch (style_) {
        case LabelStyle::Subtle: return Style::kFontSmall;
        case LabelStyle::Heading: return Style::kFontLarge;
        case LabelStyle::Title: return Style::kFontTitle;
        default: return Style::kFont;
    }
}

Rgba Label::color() const {
    Theme& t = Theme::instance();
    switch (style_) {
        case LabelStyle::Subtle: return t.subtext();
        case LabelStyle::Danger: return t.danger();
        case LabelStyle::Success: return t.success();
        default: return t.text();
    }
}

float Label::preferredHeight(float width) const {
    float lines = static_cast<float>(Gfx::wrap(text_, size(), width - 2 * Style::kPad).size());
    return lines * Gfx::lineHeight(size()) + 8;
}

void Label::draw() const {
    float s = size();
    float y = bounds_.y + 4;
    bool bold = style_ == LabelStyle::Heading || style_ == LabelStyle::Title;
    for (const auto& line : Gfx::wrap(text_, s, bounds_.w - 2 * Style::kPad)) {
        Gfx::textIn(Rect{bounds_.x + Style::kPad, y, bounds_.w - 2 * Style::kPad, Gfx::lineHeight(s)}, line, s, color(), align_, bold);
        y += Gfx::lineHeight(s);
    }
}
