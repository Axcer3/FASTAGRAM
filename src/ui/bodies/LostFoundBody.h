#pragma once
#include "ui/bodies/PostBody.h"

// Lost & Found post: LOST/FOUND tag, item and place; only the original poster can move it from Open to Claimed.
class LostFoundBody : public PostBody {
public:
    using PostBody::PostBody;

    float height(float width) const override;
    bool update(InputState& input, const Rect& area) override;
    void draw(const Rect& area) const override;
    bool showsCaption() const override { return false; }

private:
    bool canClaim(const Post* p) const;
    Rect resolveRect(const Rect& area) const;
};
