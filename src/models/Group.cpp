#include "models/Group.h"

#include <algorithm>

#include "core/TypeTag.h"

Group::Group(const std::string& name, const std::string& course, int ownerId)
    : name_(name), course_(course), ownerId_(ownerId) {
    members_.push_back(ownerId);
}

int Group::typeTag() const { return TypeTag::Group; }

bool Group::addMember(int userId) {
    if (isMember(userId)) return false;
    members_.push_back(userId);
    return true;
}

bool Group::removeMember(int userId) {
    moderators_.erase(std::remove(moderators_.begin(), moderators_.end(), userId), moderators_.end());
    auto it = std::find(members_.begin(), members_.end(), userId);
    if (it == members_.end()) return false;
    members_.erase(it);
    return true;
}

bool Group::isMember(int userId) const {
    return std::find(members_.begin(), members_.end(), userId) != members_.end();
}

RoleType Group::roleOf(int userId) const {
    if (userId == ownerId_) return RoleType::Owner;
    if (std::find(moderators_.begin(), moderators_.end(), userId) != moderators_.end()) return RoleType::Moderator;
    return RoleType::Member;
}

bool Group::setModerator(int userId, bool on) {
    if (!isMember(userId) || userId == ownerId_) return false;
    auto it = std::find(moderators_.begin(), moderators_.end(), userId);
    if (on) {
        if (it != moderators_.end()) return false;
        moderators_.push_back(userId);
    } else {
        if (it == moderators_.end()) return false;
        moderators_.erase(it);
    }
    return true;
}

bool Group::deleteBoardMessage(std::size_t index) {
    if (index >= board_.size()) return false;
    board_.erase(board_.begin() + static_cast<long>(index));
    return true;
}

void Group::postToBoard(const std::string& authorName, const std::string& text) {
    board_.push_back(authorName + ": " + text);
    if (board_.size() > 100) board_.erase(board_.begin());
}

void Group::write(BinaryWriter& out) const {
    out.writeString(name_).writeString(course_).writeInt(ownerId_);
    out.writeInts(members_).writeStrings(board_);
    out.writeInts(moderators_);   // trailing field: groups saved before roles existed end before it
}

void Group::read(BinaryReader& in) {
    name_ = in.readString();
    course_ = in.readString();
    ownerId_ = in.readInt();
    members_ = in.readInts();
    board_ = in.readStrings();
    moderators_ = in.atEnd() ? std::vector<int>{} : in.readInts();
}
