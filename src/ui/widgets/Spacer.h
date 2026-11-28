#pragma once
#include "ui/widgets/Widget.h"

// Empty vertical gap inside a list.
class Spacer : public Widget {
public:
    explicit Spacer(float height) : height_(height) {}
    float preferredHeight(float) const override { return height_; }
    void draw() const override {}

private:
    float height_;
};
