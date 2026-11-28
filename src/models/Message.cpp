#include "models/Message.h"

Message::Message(int senderId, int receiverId)
    : senderId_(senderId), receiverId_(receiverId), sentAt_(Time::now()) {}

bool Message::involves(int a, int b) const {
    return (senderId_ == a && receiverId_ == b) || (senderId_ == b && receiverId_ == a);
}

void Message::markDelivered() {
    if (status_ == MessageStatus::Sent) status_ = MessageStatus::Delivered;
}

void Message::markSeen() { status_ = MessageStatus::Seen; }

std::string Message::statusLabel() const {
    switch (status_) {
        case MessageStatus::Sent: return "Sent";
        case MessageStatus::Delivered: return "Delivered";
        case MessageStatus::Seen: return "Seen";
    }
    return "";
}

void Message::write(BinaryWriter& out) const {
    out.writeInt(senderId_).writeInt(receiverId_).writeTime(sentAt_);
    out.writeInt(static_cast<int>(status_)).writeString(reaction_);
    writeExtra(out);
}

void Message::read(BinaryReader& in) {
    senderId_ = in.readInt();
    receiverId_ = in.readInt();
    sentAt_ = in.readTime();
    int s = in.readInt();
    status_ = (s >= 0 && s <= 2) ? static_cast<MessageStatus>(s) : MessageStatus::Sent;
    reaction_ = in.readString();
    readExtra(in);
}
