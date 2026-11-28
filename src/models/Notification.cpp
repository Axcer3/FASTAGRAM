#include "models/Notification.h"

Notification::Notification(int recipientId, int actorId)
    : recipientId_(recipientId), actorId_(actorId), createdAt_(Time::now()) {}

int Notification::targetId() const {
    return target() == NotificationTarget::Post ? postId() : actorId_;
}

void Notification::write(BinaryWriter& out) const {
    out.writeInt(recipientId_).writeInt(actorId_).writeTime(createdAt_).writeBool(read_);
    writeExtra(out);
}

void Notification::read(BinaryReader& in) {
    recipientId_ = in.readInt();
    actorId_ = in.readInt();
    createdAt_ = in.readTime();
    read_ = in.readBool();
    readExtra(in);
}
