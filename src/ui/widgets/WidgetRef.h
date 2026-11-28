#pragma once
#include "ui/widgets/Widget.h"

// Lets a ListView show a widget that someone else owns (aggregation, not composition).
// Screens keep their form fields as members so typed text survives list rebuilds.
class WidgetRef : public Widget {
public:
    explicit WidgetRef(Widget& target) : target_(&target) {}

    float preferredHeight(float width) const override { return target_->preferredHeight(width); }
    void update(InputState& input) override {
        target_->setBounds(bounds_);
        target_->update(input);
    }
    void draw() const override {
        target_->setBounds(bounds_);
        target_->draw();
    }

private:
    Widget* target_;
};
