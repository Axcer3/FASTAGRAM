#include "ui/widgets/ChipGroup.h"

#include "ui/Gfx.h"
#include "ui/Style.h"

namespace {
constexpr float kChipH = 32, kGap = 8;
}

ChipGroup::ChipGroup(std::vector<std::string> items, int selected, std::function<void(int)> onChange)
    : items_(std::move(items)), selected_(selected), onChange_(std::move(onChange)) {}

std::vector<Rect> ChipGroup::layout(float ox, float oy, float width, float& total) const {
    std::vector<Rect> out;
    float x = ox + Style::kPad, y = oy + 4, right = ox + width - Style::kPad;
    for (const auto& s : items_) {
        float w = Gfx::textWidth(s, Style::kFontSmall + 1) + 26;
        if (x + w > right && x > ox + Style::kPad) {
            x = ox + Style::kPad;
            y += kChipH + kGap;
        }
        out.push_back(Rect{x, y, w, kChipH});
        x += w + kGap;
    }
    total = (y - oy) + kChipH + 4 + 4;
    return out;
}

float ChipGroup::preferredHeight(float width) const {
    float h = 0;
    layout(0, 0, width, h);
    return h;
}

void ChipGroup::update(InputState& in) {
    if (!enabled_) return;
    float h = 0;
    auto rects = layout(bounds_.x, bounds_.y, bounds_.w, h);
    for (std::size_t i = 0; i < rects.size(); ++i)
        if (in.clickIn(rects[i])) {
            selected_ = static_cast<int>(i);
            if (onChange_) onChange_(selected_);
            return;
        }
}

void ChipGroup::draw() const {
    Theme& t = Theme::instance();
    float h = 0;
    auto rects = layout(bounds_.x, bounds_.y, bounds_.w, h);
    for (std::size_t i = 0; i < rects.size(); ++i) {
        bool on = static_cast<int>(i) == selected_;
        Gfx::fillRound(rects[i], kChipH / 2, on ? t.accent() : t.surfaceAlt());
        Gfx::textIn(rects[i], items_[i], Style::kFontSmall + 1, on ? t.accentText() : t.text(), Align::Center, on);
    }
}
