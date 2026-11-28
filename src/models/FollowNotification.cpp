#include "models/FollowNotification.h"

#include "core/TypeTag.h"

using namespace std;
int FollowNotification::typeTag() const { return TypeTag::FollowNotification; }

string FollowNotification::text(const string& actorName) const {
    return actorName + (request_ ? " requested to follow you." : " started following you.");
}

void FollowNotification::writeExtra(BinaryWriter &out) const { out.writeBool(request_); }

void FollowNotification::readExtra(BinaryReader &in) { request_ = in.readBool(); }
