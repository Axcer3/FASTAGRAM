#include "ui/widgets/ListView.h"

#include <algorithm>

#include "ui/Gfx.h"

void ListView::clear() { items_.clear(); }

void ListView::add(std::unique_ptr<Widget> w, float sideMargin) { items_.push_back(Entry{std::move(w), sideMargin}); }

void ListView::clampScroll() {
    float maxScroll = std::max(0.f, contentH_ - bounds_.h);
    scroll_ = std::max(0.f, std::min(scroll_, maxScroll));
}

void ListView::layout() {
    float y = bounds_.y + padTop_ - scroll_;
    for (auto& e : items_) {
        float w = bounds_.w - 2 * e.margin;
        float h = e.widget->preferredHeight(w);
        e.widget->setBounds(Rect{bounds_.x + e.margin, y, w, h});
        y += h + gap_;
    }
    contentH_ = (y - (bounds_.y - scroll_)) + padBottom_;
}

void ListView::update(InputState& in) {
    layout();
    if (in.hover(bounds_) && in.wheel != 0) scroll_ -= in.wheel * 56.f;
    if (in.down && in.dragging() && in.pressStartedIn(bounds_) && !in.dragCaptured()) scroll_ -= in.dragDy;
    clampScroll();
    if (stickBottom_) {
        scroll_ = std::max(0.f, contentH_ - bounds_.h);
        stickBottom_ = false;
    }
    layout();

    in.setClip(bounds_);
    for (auto& e : items_)
        if (e.widget->bounds().overlaps(bounds_)) e.widget->update(in);
    in.clearClip();
    layout();  // a widget may have changed its height while updating
    clampScroll();
}

void ListView::draw() const {
    Gfx::clip(bounds_);
    for (const auto& e : items_)
        if (e.widget->bounds().overlaps(bounds_)) e.widget->draw();
    Gfx::unclip();
    if (contentH_ > bounds_.h + 1) {
        float trackH = bounds_.h - 8;
        float thumbH = std::max(30.f, trackH * bounds_.h / contentH_);
        float travel = trackH - thumbH;
        float maxScroll = contentH_ - bounds_.h;
        float ty = bounds_.y + 4 + (maxScroll > 0 ? travel * scroll_ / maxScroll : 0);
        Gfx::fillRound(Rect{bounds_.right() - 5, ty, 3, thumbH}, 1.5f, Rgba{128, 128, 140, 110});
    }
}
