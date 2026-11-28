#pragma once
#include "ui/bodies/PostBody.h"

// Event post: title, venue and time, with a "Going" toggle.
class EventBody : public PostBody {
public:
    using PostBody::PostBody;

    float height(float width) const override;
    bool update(InputState& input, const Rect& area) override;
    void draw(const Rect& area) const override;
    bool showsCaption() const override { return false; }

private:
    Rect goingRect(const Rect& area) const;
};
