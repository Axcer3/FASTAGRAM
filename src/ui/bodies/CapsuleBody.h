#pragma once
#include "ui/bodies/PhotoBody.h"

// Time-capsule post: a photo body that is veiled by a lock until the unlock date (X7).
class CapsuleBody : public PhotoBody {
public:
    using PhotoBody::PhotoBody;
    void draw(const Rect& area) const override;
};
