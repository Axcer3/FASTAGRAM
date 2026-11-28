#include "ui/bodies/TextBody.h"

#include <algorithm>

#include "models/TextPost.h"
#include "ui/Gfx.h"

namespace {
constexpr float kSize = 24;
}

float TextBody::height(float width) const {
    Post* p = post();
    if (!p) return 0;
    float lines = static_cast<float>(Gfx::wrap(p->caption(), kSize, width - 56).size());
    return std::max(width * 0.7f, lines * Gfx::lineHeight(kSize) + 80);
}

void TextBody::draw(const Rect& area) const {
    Post* p = post();
    if (!p) return;
    int seed = 0;
    if (auto* tp = dynamic_cast<TextPost*>(p)) seed = tp->backgroundSeed();
    Rgba bg = Theme::avatarColor(seed + p->authorId());
    Gfx::fillRect(area, bg);
    Gfx::fillRect(Rect{area.x, area.y, area.w, area.h / 2}, Rgba{255, 255, 255, 18});
    auto lines = Gfx::wrap(p->caption(), kSize, area.w - 56);
    float lh = Gfx::lineHeight(kSize);
    float y = area.cy() - static_cast<float>(lines.size()) * lh / 2;
    for (const auto& line : lines) {
        Gfx::textIn(Rect{area.x + 28, y, area.w - 56, lh}, line, kSize, Rgba{255, 255, 255, 255}, Align::Center, true);
        y += lh;
    }
}
