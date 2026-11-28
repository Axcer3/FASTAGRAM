#include "models/CommentNotification.h"

#include "core/TextUtil.h"
#include "core/TypeTag.h"

int CommentNotification::typeTag() const { return TypeTag::CommentNotification; }

std::string CommentNotification::text(const std::string& actorName) const {
    std::string verb = reply_ ? " replied to your comment: " : " commented: ";
    return actorName + verb + TextUtil::truncate(snippet_, 40);
}

void CommentNotification::writeExtra(BinaryWriter& out) const {
    out.writeInt(postId_).writeString(snippet_).writeBool(reply_);
}

void CommentNotification::readExtra(BinaryReader& in) {
    postId_ = in.readInt();
    snippet_ = in.readString();
    reply_ = in.readBool();
}
