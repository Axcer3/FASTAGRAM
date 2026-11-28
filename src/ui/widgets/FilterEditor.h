#pragma once
#include <functional>

#include "core/Filter.h"
#include "ui/widgets/Widget.h"

// Edits a FilterStack: one row per kind of filter with a check box (add / remove it from the stack)
// and a strength slider. Filters are applied in the order they were switched on, so they stack.
class FilterEditor : public Widget {
public:
    explicit FilterEditor(std::function<void()> onChange = {});

    const FilterStack& stack() const { return stack_; }
    void setStack(const FilterStack& s) { stack_ = s; }
    void clear() { stack_.clear(); }

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

    static constexpr float kRowH = 40.f;

private:
    Rect rowRect(std::size_t i) const;
    Rect checkRect(std::size_t i) const;
    Rect trackRect(std::size_t i) const;
    void setFromMouse(char code, const Rect& track, float mx);

    FilterStack stack_;
    std::function<void()> onChange_;
    char dragging_ = 0;     // code of the slider being dragged, 0 = none
};
