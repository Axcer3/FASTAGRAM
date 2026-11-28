#include "ui/widgets/StoryRow.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"

StoryRow::StoryRow(AppContext& ctx) : ctx_(ctx) {
    int me = ctx.me();
    items_.push_back(Item{me, true, !ctx.services.stories().activeBy(me, me).empty(), true});
    for (const auto& row : ctx.services.stories().rowFor(me))
        if (row.authorId != me) items_.push_back(Item{row.authorId, false, true, row.allSeen});
}

float StoryRow::maxScroll() const {
    return std::max(0.f, static_cast<float>(items_.size()) * kItemW + Style::kPad * 2 - bounds_.w);
}

Rect StoryRow::circleRect(std::size_t i) const {
    float cx = bounds_.x + Style::kPad + kItemW / 2 + static_cast<float>(i) * kItemW - scrollX_;
    return Rect{cx - 34, bounds_.y + 8, 68, 68};
}

void StoryRow::update(InputState& in) {
    if (in.down && in.dragging() && in.pressStartedIn(bounds_)) scrollX_ -= in.dragDx;
    scrollX_ = std::max(0.f, std::min(scrollX_, maxScroll()));
    for (std::size_t i = 0; i < items_.size(); ++i) {
        Rect c = circleRect(i);
        if (c.x < bounds_.x || c.right() > bounds_.right()) continue;
        const Item& it = items_[i];
        if (it.own) {
            Rect plus{c.right() - 24, c.bottom() - 24, 26, 26};
            if (in.clickIn(plus) || (!it.hasStories && in.clickIn(c))) {
                ctx_.newPostKind = "Story";
                ctx_.nav.switchTab(2);
                return;
            }
        }
        if (in.clickIn(c)) return ScreenFactory::openStories(ctx_, it.authorId);
    }
}

void StoryRow::draw() const {
    Theme& t = Theme::instance();
    Gfx::fillRect(bounds_, t.surface());
    Gfx::line(bounds_.x, bounds_.bottom() - 1, bounds_.right(), bounds_.bottom() - 1, 1, t.border());
    for (std::size_t i = 0; i < items_.size(); ++i) {
        Rect c = circleRect(i);
        if (c.x < bounds_.x || c.right() > bounds_.right()) continue;
        const Item& it = items_[i];
        Account* a = ctx_.services.users().byId(it.authorId);
        if (it.hasStories) {
            bool unseen = !it.seen && !it.own;
            Gfx::ring(c.cx(), c.cy(), 32, 3.5f, unseen ? t.accent() : t.border());
        }
        Gfx::avatar(c.cx(), c.cy(), 28, a ? a->avatarSeed() : 0, a ? a->displayName() : "?");
        if (it.own) {
            Rect plus{c.right() - 24, c.bottom() - 24, 26, 26};
            Gfx::circle(plus.cx(), plus.cy(), 11, t.accent());
            Gfx::ring(plus.cx(), plus.cy(), 12, 2, t.surface());
            Gfx::line(plus.cx() - 5, plus.cy(), plus.cx() + 5, plus.cy(), 2, Rgba{255, 255, 255, 255});
            Gfx::line(plus.cx(), plus.cy() - 5, plus.cx(), plus.cy() + 5, 2, Rgba{255, 255, 255, 255});
        }
        std::string label = it.own ? "Your story" : (a ? a->displayName() : "?");
        Gfx::textIn(Rect{c.cx() - kItemW / 2 + 3, bounds_.y + 80, kItemW - 6, 18}, label, Style::kFontSmall,
                    it.seen && !it.own ? t.subtext() : t.text(), Align::Center);
    }
}
