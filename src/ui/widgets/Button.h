#pragma once
#include <functional>
#include <string>

#include "ui/Gfx.h"
#include "ui/widgets/Widget.h"

enum class ButtonStyle { Primary, Secondary, Danger, Text };

class Button : public Widget {
public:
    Button(std::string label, std::function<void()> onClick, ButtonStyle style = ButtonStyle::Primary);

    Button& setLabel(const std::string& l) { label_ = l; return *this; }
    Button& setStyle(ButtonStyle s) { style_ = s; return *this; }
    Button& setHeight(float h) { height_ = h; return *this; }
    const std::string& label() const { return label_; }

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    std::string label_;
    std::function<void()> onClick_;
    ButtonStyle style_;
    float height_;
    bool pressed_ = false;
    bool hover_ = false;
};
