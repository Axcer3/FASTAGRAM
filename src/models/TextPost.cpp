#include "models/TextPost.h"

#include "core/TypeTag.h"

int TextPost::typeTag() const { return TypeTag::TextPost; }

void TextPost::writeExtra(BinaryWriter& out) const { out.writeInt(backgroundSeed_); }

void TextPost::readExtra(BinaryReader& in) { backgroundSeed_ = in.readInt(); }
