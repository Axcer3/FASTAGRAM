#include "ui/bodies/PhotoBody.h"

#include "ui/Gfx.h"

Rect PhotoBody::arrowRect(const Rect& area, bool next) const {
    return Rect{next ? area.right() - 46 : area.x + 10, area.cy() - 18, 36, 36};
}

bool PhotoBody::update(InputState& in, const Rect& area) {
    Post* p = post();
    if (!p) return false;
    int n = static_cast<int>(p->imageCount());
    if (n < 2) return false;
    Rect left{area.x, area.y, area.w * 0.25f, area.h};
    Rect right{area.right() - area.w * 0.25f, area.y, area.w * 0.25f, area.h};
    in.requestTooltip(arrowRect(area, false), "Previous picture");
    in.requestTooltip(arrowRect(area, true), "Next picture");
    if (in.clickIn(left)) {
        index_ = (index_ + n - 1) % n;
        return true;
    }
    if (in.clickIn(right)) {
        index_ = (index_ + 1) % n;
        return true;
    }
    return false;
}

void PhotoBody::draw(const Rect& area) const {
    Post* p = post();
    if (!p) return;
    if (p->imageCount() == 0) {
        drawCard(area);
        return;
    }
    int n = static_cast<int>(p->imageCount());
    int i = index_ < n ? index_ : 0;
    Gfx::picture(p->imageAt(static_cast<std::size_t>(i)), area, p->filters());
    if (n > 1) {
        Gfx::fillRound(Rect{area.right() - 56, area.y + 10, 46, 24}, 12, Rgba{0, 0, 0, 150});
        Gfx::textIn(Rect{area.right() - 56, area.y + 10, 46, 24}, std::to_string(i + 1) + "/" + std::to_string(n),
                    13, Rgba{255, 255, 255, 255}, Align::Center);
        for (bool next : {false, true}) {   // arrow buttons at the sides (the picture edges also work as tap areas)
            Rect a = arrowRect(area, next);
            Gfx::circle(a.cx(), a.cy(), 17, Rgba{0, 0, 0, 120});
            float dx = next ? -4.f : 4.f;
            Gfx::line(a.cx() + dx, a.cy() - 8, a.cx() - dx, a.cy(), 2.5f, Rgba{255, 255, 255, 235});
            Gfx::line(a.cx() - dx, a.cy(), a.cx() + dx, a.cy() + 8, 2.5f, Rgba{255, 255, 255, 235});
        }
        float x = area.cx() - static_cast<float>(n) * 7;
        for (int d = 0; d < n; ++d)
            Gfx::circle(x + static_cast<float>(d) * 14 + 7, area.bottom() - 12, d == i ? 4.f : 3.f,
                        d == i ? Rgba{255, 255, 255, 255} : Rgba{255, 255, 255, 130});
    }
}
