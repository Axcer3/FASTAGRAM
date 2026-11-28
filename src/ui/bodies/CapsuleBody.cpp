#include "ui/bodies/CapsuleBody.h"

#include "models/TimeCapsulePost.h"
#include "ui/Gfx.h"

void CapsuleBody::draw(const Rect& area) const {
    PhotoBody::draw(area);
    auto* cap = dynamic_cast<TimeCapsulePost*>(post());
    if (!cap) return;
    Time now = Time::now();
    if (cap->sealed(now)) {  // only the author gets this far; everybody else cannot see the post at all
        Gfx::fillRect(area, Rgba{0, 0, 0, 170});
        Gfx::icon(Icon::Lock, Rect{area.cx() - 26, area.cy() - 50, 52, 52}, Rgba{255, 255, 255, 255}, 3.f);
        Gfx::textIn(Rect{area.x, area.cy() + 12, area.w, 24}, "Sealed time capsule", 18, Rgba{255, 255, 255, 255}, Align::Center, true);
        Gfx::textIn(Rect{area.x, area.cy() + 38, area.w, 22}, "Opens " + cap->unlockAt().format(), 14, Rgba{230, 230, 235, 255}, Align::Center);
    } else {
        Gfx::fillRound(Rect{area.x + 10, area.y + 10, 118, 24}, 12, Rgba{0, 0, 0, 150});
        Gfx::textIn(Rect{area.x + 10, area.y + 10, 118, 24}, "Time capsule", 13, Rgba{255, 255, 255, 255}, Align::Center);
    }
}
