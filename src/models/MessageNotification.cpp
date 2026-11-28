#include "models/MessageNotification.h"

#include "core/TypeTag.h"

int MessageNotification::typeTag() const { return TypeTag::MessageNotification; }

std::string MessageNotification::text(const std::string& actorName) const {
    return request_ ? actorName + " sent you a message request." : actorName + " sent you a message.";
}

void MessageNotification::writeExtra(BinaryWriter& out) const { out.writeBool(request_); }

void MessageNotification::readExtra(BinaryReader& in) { request_ = in.readBool(); }
