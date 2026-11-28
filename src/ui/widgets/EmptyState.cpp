#include "ui/widgets/EmptyState.h"

#include "ui/Style.h"

void EmptyState::draw() const {
    Theme& t = Theme::instance();
    Gfx::icon(icon_, Rect{bounds_.cx() - 22, bounds_.y + 34, 44, 44}, t.subtext(), 2.5f);
    float y = bounds_.y + 90;
    for (const auto& line : Gfx::wrap(message_, Style::kFont, bounds_.w - 60)) {
        Gfx::textIn(Rect{bounds_.x + 30, y, bounds_.w - 60, 22}, line, Style::kFont, t.subtext(), Align::Center);
        y += 22;
    }
}
