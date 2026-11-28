#pragma once
#include "ui/bodies/PostBody.h"

// One picture, or a swipeable carousel with arrow buttons, page dots and a 1/N counter (tapping the left or right edge also flips).
class PhotoBody : public PostBody {
public:
    using PostBody::PostBody;

    float height(float width) const override { return width; }
    bool update(InputState& input, const Rect& area) override;
    void draw(const Rect& area) const override;

protected:
    Rect arrowRect(const Rect& area, bool next) const;
    int index_ = 0;
};
