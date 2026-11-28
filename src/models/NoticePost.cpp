#include "models/NoticePost.h"

#include "core/TypeTag.h"

int NoticePost::typeTag() const { return TypeTag::NoticePost; }

void NoticePost::writeExtra(BinaryWriter& out) const { out.writeString(audience_).writeBool(urgent_); }

void NoticePost::readExtra(BinaryReader& in) {
    audience_ = in.readString();
    urgent_ = in.readBool();
}
