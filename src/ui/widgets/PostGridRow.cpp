#include "ui/widgets/PostGridRow.h"

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"

Rect PostGridRow::cell(std::size_t i) const {
    float s = (bounds_.w - 4) / 3;
    return Rect{bounds_.x + static_cast<float>(i) * (s + 2), bounds_.y, s, s};
}

void PostGridRow::update(InputState& in) {
    for (std::size_t i = 0; i < ids_.size(); ++i)
        if (in.clickIn(cell(i))) return ScreenFactory::openPost(ctx_, ids_[i]);
}

void PostGridRow::draw() const {
    Theme& t = Theme::instance();
    for (std::size_t i = 0; i < ids_.size(); ++i) {
        Post* p = ctx_.services.posts().find(ids_[i]);
        Rect c = cell(i);
        if (!p) {
            Gfx::fillRect(c, t.surfaceAlt());
            continue;
        }
        auto images = p->images();
        bool sealed = p->kind() == PostKind::TimeCapsule && !p->visibleTo(-1, Time::now());
        if (!images.empty() && !sealed) {
            Gfx::picture(images[0], c, p->filters());
        } else {
            Rgba bg = p->kind() == PostKind::Notice ? t.accent() : Theme::avatarColor(p->authorId() + p->id());
            Gfx::fillRect(c, bg);
            if (sealed) {
                Gfx::icon(Icon::Lock, Rect{c.cx() - 14, c.cy() - 20, 28, 28}, Rgba{255, 255, 255, 255}, 2.5f);
                Gfx::textIn(Rect{c.x, c.cy() + 10, c.w, 18}, "Capsule", 13, Rgba{255, 255, 255, 255}, Align::Center, true);
            } else {
                Gfx::textIn(Rect{c.x + 6, c.y + 6, c.w - 12, 16}, p->kindName(), 12, Rgba{255, 255, 255, 220}, Align::Left, true);
                float y = c.y + 26;
                int lines = 0;
                for (const auto& line : Gfx::wrap(p->caption(), 13, c.w - 12)) {
                    if (++lines > 4) break;
                    Gfx::text(line, c.x + 6, y, 13, Rgba{255, 255, 255, 255});
                    y += 16;
                }
            }
        }
        if (p->pinned()) Gfx::icon(Icon::Pin, Rect{c.x + 5, c.y + 5, 18, 18}, Rgba{255, 255, 255, 255}, 1.8f);
        if (images.size() > 1) Gfx::icon(Icon::Image, Rect{c.right() - 24, c.y + 5, 18, 18}, Rgba{255, 255, 255, 255}, 1.8f);
        if (!p->isPublished(Time::now())) {
            Gfx::fillRect(Rect{c.x, c.bottom() - 18, c.w, 18}, Rgba{0, 0, 0, 160});
            Gfx::textIn(Rect{c.x, c.bottom() - 18, c.w, 18}, p->draft() ? "Draft" : "Scheduled", 12, Rgba{255, 255, 255, 255}, Align::Center);
        }
    }
}
