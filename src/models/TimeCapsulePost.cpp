#include "models/TimeCapsulePost.h"

#include "core/TypeTag.h"

int TimeCapsulePost::typeTag() const { return TypeTag::TimeCapsulePost; }

std::vector<std::string> TimeCapsulePost::images() const {
    if (image_.empty()) return {};
    return {image_};
}

bool TimeCapsulePost::visibleTo(int viewerId, const Time& now) const {
    return viewerId == authorId() || !sealed(now);
}

void TimeCapsulePost::writeExtra(BinaryWriter& out) const {
    out.writeString(image_).writeTime(unlockAt_);
}

void TimeCapsulePost::readExtra(BinaryReader& in) {
    image_ = in.readString();
    unlockAt_ = in.readTime();
}
