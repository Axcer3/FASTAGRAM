#pragma once
#include "ui/bodies/PostBody.h"

// Notice post: an official announcement with a coloured banner (urgent notices are red).
class NoticeBody : public PostBody {
public:
    using PostBody::PostBody;

    float height(float width) const override;
    void draw(const Rect& area) const override;
    bool showsCaption() const override { return false; }
};
