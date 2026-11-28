#pragma once
#include <string>

#include "ui/Gfx.h"
#include "ui/widgets/Widget.h"

enum class LabelStyle { Body, Subtle, Heading, Title, Danger, Success };

// Wrapped static text.
class Label : public Widget {
public:
    explicit Label(std::string text, LabelStyle style = LabelStyle::Body, Align align = Align::Left);

    void setText(const std::string& t) { text_ = t; }
    void setStyle(LabelStyle s) { style_ = s; }
    float preferredHeight(float width) const override;
    void draw() const override;

private:
    float size() const;
    Rgba color() const;

    std::string text_;
    LabelStyle style_;
    Align align_;
};
