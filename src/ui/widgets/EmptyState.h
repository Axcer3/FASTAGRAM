#pragma once
#include <string>

#include "ui/Gfx.h"
#include "ui/widgets/Widget.h"

// Centred "nothing here yet" message.
class EmptyState : public Widget {
public:
    EmptyState(std::string message, Icon icon = Icon::Image) : message_(std::move(message)), icon_(icon) {}
    float preferredHeight(float) const override { return 170; }
    void draw() const override;

private:
    std::string message_;
    Icon icon_;
};
