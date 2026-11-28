#include "models/TextMessage.h"

#include "core/TypeTag.h"

int TextMessage::typeTag() const { return TypeTag::TextMessage; }

void TextMessage::writeExtra(BinaryWriter& out) const { out.writeString(body_); }

void TextMessage::readExtra(BinaryReader& in) { body_ = in.readString(); }
