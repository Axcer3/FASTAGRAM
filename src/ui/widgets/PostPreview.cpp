#include "ui/widgets/PostPreview.h"

#include "ui/Gfx.h"
#include "ui/Style.h"

float PostPreview::pictureHeight(float width) const {
    if (image_.empty()) return 0;
    switch (aspect_) {
        case 2: return width * 1.25f;
        case 3: return width * 0.56f;
        default: return width;
    }
}

float PostPreview::preferredHeight(float width) const {
    float inner = width - 2 * Style::kPad;
    float h = 28 + pictureHeight(inner);
    if (!caption_.empty()) h += static_cast<float>(Gfx::wrap(caption_, Style::kFont, inner).size()) * Gfx::lineHeight(Style::kFont) + 8;
    return h + 12;
}

void PostPreview::draw() const {
    Theme& t = Theme::instance();
    float x = bounds_.x + Style::kPad, w = bounds_.w - 2 * Style::kPad, y = bounds_.y;
    Gfx::text("Preview", x, y + 2, Style::kFont, t.text(), true);
    y += 28;
    float ph = pictureHeight(w);
    if (ph > 0) {
        Gfx::picture(image_, Rect{x, y, w, ph}, filters_);
        y += ph + 8;
    }
    for (const auto& line : Gfx::wrap(caption_, Style::kFont, w)) {
        Gfx::text(line, x, y, Style::kFont, t.text());
        y += Gfx::lineHeight(Style::kFont);
    }
}
