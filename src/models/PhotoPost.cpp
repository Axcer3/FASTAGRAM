#include "models/PhotoPost.h"

#include "core/TypeTag.h"

int PhotoPost::typeTag() const { return TypeTag::PhotoPost; }

void PhotoPost::writeExtra(BinaryWriter& out) const { out.writeString(image_); }

void PhotoPost::readExtra(BinaryReader& in) { image_ = in.readString(); }
