#include "models/LostFoundPost.h"

#include "core/TypeTag.h"

int LostFoundPost::typeTag() const { return TypeTag::LostFoundPost; }

std::string LostFoundPost::kindName() const {
    std::string base = lost_ ? "LOST" : "FOUND";
    return isClaimed() ? base + " (claimed)" : base;
}

bool LostFoundPost::claim(int requestingUserId) {
    if (requestingUserId != authorId() || status_ != LostFoundStatus::Open) return false;
    status_ = LostFoundStatus::Claimed;
    return true;
}

// The stored boolean keeps its old meaning ("resolved") so earlier data files still load.
void LostFoundPost::writeExtra(BinaryWriter& out) const {
    out.writeString(item_).writeString(location_).writeBool(lost_).writeBool(isClaimed());
}

void LostFoundPost::readExtra(BinaryReader& in) {
    item_ = in.readString();
    location_ = in.readString();
    lost_ = in.readBool();
    status_ = in.readBool() ? LostFoundStatus::Claimed : LostFoundStatus::Open;
}
