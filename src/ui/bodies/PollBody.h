#pragma once
#include "ui/bodies/PostBody.h"

// Poll post: question plus tappable options; results show after voting.
class PollBody : public PostBody {
public:
    using PostBody::PostBody;

    float height(float width) const override;
    bool update(InputState& input, const Rect& area) override;
    void draw(const Rect& area) const override;
    bool showsCaption() const override { return false; }

private:
    float questionHeight(float width) const;
    Rect optionRect(const Rect& area, int i) const;
};
