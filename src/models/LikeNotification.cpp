#include "models/LikeNotification.h"

#include "core/TypeTag.h"

int LikeNotification::typeTag() const { return TypeTag::LikeNotification; }

void LikeNotification::writeExtra(BinaryWriter& out) const { out.writeInt(postId_); }

void LikeNotification::readExtra(BinaryReader& in) { postId_ = in.readInt(); }
