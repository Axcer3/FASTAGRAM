#include "models/MentionNotification.h"

#include "core/TypeTag.h"

int MentionNotification::typeTag() const { return TypeTag::MentionNotification; }

void MentionNotification::writeExtra(BinaryWriter& out) const { out.writeInt(postId_); }

void MentionNotification::readExtra(BinaryReader& in) { postId_ = in.readInt(); }
