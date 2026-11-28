#include "ui/widgets/HighlightRow.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"

HighlightRow::HighlightRow(AppContext& ctx, int ownerId) : ctx_(ctx), ownerId_(ownerId) {
    for (Story* s : ctx.services.stories().highlightsOf(ownerId, ctx.me()))
        if (std::find(titles_.begin(), titles_.end(), s->highlightTitle()) == titles_.end()) titles_.push_back(s->highlightTitle());
}

Rect HighlightRow::circle(std::size_t i) const {
    float cx = bounds_.x + Style::kPad + 38 + static_cast<float>(i) * 80;
    return Rect{cx - 31, bounds_.y + 8, 62, 62};
}

void HighlightRow::update(InputState& in) {
    for (std::size_t i = 0; i < titles_.size(); ++i) {
        if (circle(i).right() > bounds_.right()) break;
        if (in.clickIn(circle(i))) return ScreenFactory::openStories(ctx_, ownerId_, true, titles_[i]);
    }
}

void HighlightRow::draw() const {
    Theme& t = Theme::instance();
    Gfx::fillRect(bounds_, t.surface());
    for (std::size_t i = 0; i < titles_.size(); ++i) {
        Rect c = circle(i);
        if (c.right() > bounds_.right()) break;
        Gfx::ring(c.cx(), c.cy(), 31, 2, t.border());
        Gfx::avatar(c.cx(), c.cy(), 26, static_cast<int>(titles_[i].size()) * 3 + 1, titles_[i]);
        Gfx::textIn(Rect{c.cx() - 38, bounds_.y + 76, 76, 18}, titles_[i], Style::kFontSmall, t.text(), Align::Center);
    }
}
