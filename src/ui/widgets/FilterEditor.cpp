#include "ui/widgets/FilterEditor.h"

#include <algorithm>
#include <cmath>

#include "ui/Gfx.h"
#include "ui/Style.h"

FilterEditor::FilterEditor(std::function<void()> onChange) : onChange_(std::move(onChange)) {}

float FilterEditor::preferredHeight(float) const {
    return kRowH * static_cast<float>(FilterStack::availableCodes().size()) + 6;
}

Rect FilterEditor::rowRect(std::size_t i) const {
    return Rect{bounds_.x, bounds_.y + 3 + kRowH * static_cast<float>(i), bounds_.w, kRowH};
}
Rect FilterEditor::checkRect(std::size_t i) const {
    Rect r = rowRect(i);
    return Rect{r.x + Style::kPad, r.y, 128, r.h};
}
Rect FilterEditor::trackRect(std::size_t i) const {
    Rect r = rowRect(i);
    float x = r.x + Style::kPad + 136;
    return Rect{x, r.y + 6, r.right() - Style::kPad - 46 - x, r.h - 12};
}

void FilterEditor::setFromMouse(char code, const Rect& track, float mx) {
    Filter* f = stack_.find(code);
    if (!f) return;
    float t = std::clamp((mx - track.x) / track.w, 0.f, 1.f);
    int value = f->minStrength() + static_cast<int>(std::lround(t * static_cast<float>(f->maxStrength() - f->minStrength())));
    value = static_cast<int>(std::lround(static_cast<float>(value) / 5.f)) * 5;   // steps of 5 %
    if (value != f->strength()) {
        f->setStrength(value);
        if (onChange_) onChange_();
    }
}

void FilterEditor::update(InputState& in) {
    if (!enabled_) return;
    const auto& codes = FilterStack::availableCodes();
    for (std::size_t i = 0; i < codes.size(); ++i) {
        char code = codes[i];
        Rect check = checkRect(i);
        in.requestTooltip(check, stack_.has(code) ? "Remove this filter from the stack" : "Add this filter to the stack");
        if (in.clickIn(check)) {
            if (stack_.has(code)) stack_.remove(code);
            else stack_.add(FilterStack::makeFilter(code));
            if (onChange_) onChange_();
            return;
        }
        Rect track = trackRect(i);
        if (!stack_.has(code)) continue;
        Rect grab = track.inset(-6, -6);
        if (in.hover(grab)) {
            in.requestCursor(Cursor::Hand);
            in.requestTooltip(grab, "Drag to set the strength");
        }
        if (in.pressed && in.hover(grab)) {
            dragging_ = code;
            in.captureDrag();
        }
        if (dragging_ == code) {
            if (in.down || in.released) {
                in.captureDrag();
                setFromMouse(code, track, in.mx);
            }
            if (!in.down) dragging_ = 0;
        }
    }
    if (!in.down) dragging_ = 0;
}

void FilterEditor::draw() const {
    Theme& t = Theme::instance();
    const auto& codes = FilterStack::availableCodes();
    for (std::size_t i = 0; i < codes.size(); ++i) {
        char code = codes[i];
        auto probe = FilterStack::makeFilter(code);
        Filter* active = stack_.find(code);
        Rect check = checkRect(i);
        Rect box{check.x, check.cy() - 10, 20, 20};
        Gfx::fillRound(box, 5, active ? t.accent() : t.surfaceAlt());
        if (!active) Gfx::outlineRound(box, 5, 1.5f, t.border());
        else Gfx::icon(Icon::Check, Rect{box.x + 3, box.y + 3, 14, 14}, t.accentText(), 2.f);
        Gfx::text(probe->name() == "Tint" ? "Warm / Cool" : probe->name(), box.right() + 10, check.cy() - 9, Style::kFont, t.text(), active != nullptr);

        Rect track = trackRect(i);
        float ty = track.cy();
        Gfx::fillRound(Rect{track.x, ty - 2, track.w, 4}, 2, t.border());
        if (active) {
            float span = static_cast<float>(active->maxStrength() - active->minStrength());
            float frac = static_cast<float>(active->strength() - active->minStrength()) / span;
            float zero = static_cast<float>(-active->minStrength()) / span;          // where 0 % sits on the track
            float x0 = track.x + track.w * std::min(zero, frac), x1 = track.x + track.w * std::max(zero, frac);
            Gfx::fillRound(Rect{x0, ty - 2, std::max(2.f, x1 - x0), 4}, 2, t.accent());
            Gfx::circle(track.x + track.w * frac, ty, 8, t.accent());
            Gfx::circle(track.x + track.w * frac, ty, 3.5f, t.accentText());
            Gfx::textIn(Rect{track.right() + 6, ty - 10, 40, 20}, std::to_string(active->strength()) + "%", Style::kFontSmall, t.text(), Align::Right, true);
        } else {
            Gfx::textIn(Rect{track.right() + 6, ty - 10, 40, 20}, "off", Style::kFontSmall, t.subtext(), Align::Right);
        }
    }
}
