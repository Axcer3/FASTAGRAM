#pragma once
#include <functional>
#include <string>

#include "ui/widgets/Widget.h"

// A labelled on/off switch row.
class Toggle : public Widget {
public:
    Toggle(std::string label, bool value, std::function<void(bool)> onChange, std::string hint = "");

    bool value() const { return value_; }
    float preferredHeight(float) const override { return hint_.empty() ? 52.f : 64.f; }
    void update(InputState& input) override;
    void draw() const override;

private:
    std::string label_, hint_;
    bool value_;
    std::function<void(bool)> onChange_;
};
