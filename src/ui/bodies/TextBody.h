#pragma once
#include "ui/bodies/PostBody.h"

// Text post: the message on a coloured card.
class TextBody : public PostBody {
public:
    using PostBody::PostBody;

    float height(float width) const override;
    void draw(const Rect& area) const override;
    bool showsCaption() const override { return false; }
};
