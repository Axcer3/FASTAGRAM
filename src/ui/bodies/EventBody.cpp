#include "ui/bodies/EventBody.h"

#include "models/EventPost.h"
#include "ui/Gfx.h"
#include "ui/Style.h"

namespace {
constexpr float kTitle = 21;
}

float EventBody::height(float width) const {
    Post* p = post();
    if (!p) return 0;
    return 24 + static_cast<float>(Gfx::wrap(p->caption(), kTitle, width - 2 * Style::kPad - 40).size()) * Gfx::lineHeight(kTitle) + 62 + 56;
}

Rect EventBody::goingRect(const Rect& area) const { return Rect{area.x + Style::kPad, area.bottom() - 52, 130, 38}; }

bool EventBody::update(InputState& in, const Rect& area) {
    auto* ev = dynamic_cast<EventPost*>(post());
    if (!ev) return false;
    if (in.clickIn(goingRect(area))) {
        Result r = ctx_.services.posts().toggleGoing(postId_, ctx_.me());
        ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
        return true;
    }
    return false;
}

void EventBody::draw(const Rect& area) const {
    auto* ev = dynamic_cast<EventPost*>(post());
    if (!ev) return;
    Theme& t = Theme::instance();
    Time now = Time::now();
    drawCard(area);
    Gfx::fillRect(Rect{area.x, area.y, 6, area.h}, ev->isOver(now) ? t.subtext() : t.accent());
    Gfx::icon(Icon::Calendar, Rect{area.x + Style::kPad + 2, area.y + 18, 28, 28}, t.accent(), 2.f);
    float y = area.y + 20;
    for (const auto& line : Gfx::wrap(ev->caption(), kTitle, area.w - 2 * Style::kPad - 40)) {
        Gfx::text(line, area.x + Style::kPad + 40, y, kTitle, t.text(), true);
        y += Gfx::lineHeight(kTitle);
    }
    y += 6;
    Gfx::text("Where: " + ev->venue(), area.x + Style::kPad + 40, y, Style::kFont, t.subtext());
    Gfx::text("When:  " + ev->startsAt().format() + (ev->isOver(now) ? "  (over)" : "  (" + ev->startsAt().label() + ")"),
              area.x + Style::kPad + 40, y + 22, Style::kFont, t.subtext());

    Rect g = goingRect(area);
    bool going = ev->isGoing(ctx_.me());
    Gfx::fillRound(g, 10, going ? t.success() : t.accent());
    Gfx::textIn(g, going ? "Going" : "I'm going", Style::kFont, Rgba{255, 255, 255, 255}, Align::Center, true);
    Gfx::text(std::to_string(ev->goingCount()) + " going", g.right() + 14, g.y + 10, Style::kFont, t.subtext());
}
