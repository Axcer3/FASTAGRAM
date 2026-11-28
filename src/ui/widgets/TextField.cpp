#include "ui/widgets/TextField.h"

#include <cmath>

#include "core/TextUtil.h"
#include "ui/Style.h"

TextField::TextField(std::string placeholder) : placeholder_(std::move(placeholder)) {}

TextField& TextField::setText(const std::string& t) {
    text_ = t.size() > maxLength_ ? t.substr(0, maxLength_) : t;
    return *this;
}

std::string TextField::shown() const {
    if (!password_) return text_;
    std::string dots;
    for (unsigned char c : text_)
        if ((c & 0xC0) != 0x80) dots += '*';
    return dots;
}

void TextField::append(const std::string& s) {
    for (char c : s) {
        if (text_.size() >= maxLength_) return;
        if (c == '\n' && maxLines_ <= 1) continue;
        if (c == '\r') continue;
        text_ += c;
    }
}

float TextField::preferredHeight(float width) const {
    if (maxLines_ <= 1) return Style::kFieldHeight;
    float lh = Gfx::lineHeight(Style::kFont);
    int lines = static_cast<int>(Gfx::wrap(text_, Style::kFont, width - 2 * Style::kPad - 16).size());
    lines = std::max(2, std::min(maxLines_, lines));
    return 20 + static_cast<float>(lines) * lh;
}

void TextField::update(InputState& in) {
    trackHover(in, Cursor::Text);
    if (!enabled_) {
        focused_ = false;
        return;
    }
    if (wantFocus_) {
        in.setFocus(this);
        wantFocus_ = false;
    }
    if (in.clickIn(bounds_)) in.setFocus(this);
    else if (in.pressed && in.hasFocus(this) && !bounds_.contains(in.mx, in.my)) in.clearFocus();
    focused_ = in.hasFocus(this);
    if (!focused_) return;

    if (!in.typed.empty()) append(in.typed);
    if (in.ctrlV && !in.pasted.empty()) {
        std::string p = in.pasted;
        if (maxLines_ <= 1) p = p.substr(0, p.find('\n'));
        append(p);
    }
    if (in.backspace) TextUtil::popLastChar(text_);
    if (in.enter) {
        if (maxLines_ > 1) append("\n");
        else if (onSubmit_) onSubmit_();
    }
}

void TextField::draw() const {
    Theme& t = Theme::instance();
    Gfx::fillRound(bounds_, Style::kRadius, t.surfaceAlt());
    Gfx::outlineRound(bounds_, Style::kRadius, focused_ ? 2.f : 1.f, focused_ ? t.accent() : t.border());
    Rect inner = bounds_.inset(12, 0);
    float size = Style::kFont;
    bool cursorOn = focused_ && std::fmod(Gfx::time(), 1.0) < 0.6;

    if (maxLines_ <= 1) {
        std::string s = shown();
        if (s.empty()) {
            Gfx::textIn(inner, placeholder_, size, t.subtext());
            if (cursorOn) Gfx::line(inner.x, bounds_.cy() - 9, inner.x, bounds_.cy() + 9, 1.5f, t.text());
            return;
        }
        while (!s.empty() && Gfx::textWidth(s, size) > inner.w - 4) s.erase(0, 1);  // keep the end visible
        while (!s.empty() && (static_cast<unsigned char>(s[0]) & 0xC0) == 0x80) s.erase(0, 1);
        Gfx::text(s, inner.x, bounds_.cy() - size / 2, size, t.text());
        if (cursorOn) {
            float cx = inner.x + Gfx::textWidth(s, size) + 1;
            Gfx::line(cx, bounds_.cy() - 9, cx, bounds_.cy() + 9, 1.5f, t.text());
        }
        return;
    }

    float lh = Gfx::lineHeight(size);
    if (text_.empty()) {
        Gfx::text(placeholder_, inner.x, bounds_.y + 10, size, t.subtext());
        if (cursorOn) Gfx::line(inner.x, bounds_.y + 10, inner.x, bounds_.y + 10 + size, 1.5f, t.text());
        return;
    }
    auto lines = Gfx::wrap(text_, size, inner.w - 4);
    std::size_t first = lines.size() > static_cast<std::size_t>(maxLines_) ? lines.size() - static_cast<std::size_t>(maxLines_) : 0;
    float y = bounds_.y + 10;
    for (std::size_t i = first; i < lines.size(); ++i, y += lh) Gfx::text(lines[i], inner.x, y, size, t.text());
    if (cursorOn) {
        float cx = inner.x + Gfx::textWidth(lines.back(), size) + 1;
        float cy = y - lh;
        Gfx::line(cx, cy, cx, cy + size, 1.5f, t.text());
    }
}
