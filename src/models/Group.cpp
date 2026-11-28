
#include "models/Group.h"
#include "core/TypeTag.h"

using namespace std;

Group::Group(const string& name, const string& course, int ownerId)
    : name_(name), course_(course), ownerId_(ownerId) {

    members_.push_back(ownerId);
}

int Group::typeTag() const {
    return TypeTag::Group;
}

bool Group::addMember(int userId) {
    if (isMember(userId)) {
        return false;
    }

    members_.push_back(userId);
    return true;
}

bool Group::removeMember(int userId) {
    if (userId == ownerId_) {
        return false;
    }

    if (!isMember(userId)) {
        return false;
    }

    // Remove the user from moderators
    for (int i = 0; i < moderators_.size(); i++) {
        if (moderators_[i] == userId) {
            moderators_.erase(moderators_.begin() + i);
            break;
        }
    }

    // Remove the user from members
    for (int i = 0; i < members_.size(); i++) {
        if (members_[i] == userId) {
            members_.erase(members_.begin() + i);
            return true;
        }
    }

    return false;
}

bool Group::isMember(int userId) const {
    for (int i = 0; i < members_.size(); i++) {
        if (members_[i] == userId) {
            return true;
        }
    }

    return false;
}

RoleType Group::roleOf(int userId) const {
    if (userId == ownerId_ && isMember(userId)) {
        return RoleType::Owner;
    }

    for (int i = 0; i < moderators_.size(); i++) {
        if (moderators_[i] == userId && isMember(userId)) {
            return RoleType::Moderator;
        }
    }

    return RoleType::Member;
}

bool Group::setModerator(int userId, bool on) {
    if (!isMember(userId)) {
        return false;
    }

    if (userId == ownerId_) {
        return false;
    }

    bool alreadyMod = false;

    for (int i = 0; i < moderators_.size(); i++) {
        if (moderators_[i] == userId) {
            alreadyMod = true;
            break;
        }
    }

    if (on) {
        if (alreadyMod) {
            return false;
        }

        moderators_.push_back(userId);
    }
    else {
        if (!alreadyMod) {
            return false;
        }

        for (int i = 0; i < moderators_.size(); i++) {
            if (moderators_[i] == userId) {
                moderators_.erase(moderators_.begin() + i);
                break;
            }
        }
    }

    return true;
}

bool Group::deleteBoardMessage(size_t index) {
    if (index >= board_.size()) {
        return false;
    }

    board_.erase(board_.begin() + index);
    return true;
}

void Group::postToBoard(const string& authorName, const string& text) {
    string message = authorName + ": " + text;

    board_.push_back(message);

    if (board_.size() > 100) {
        board_.erase(board_.begin());
    }
}

void Group::write(BinaryWriter& out) const {
    out.writeString(name_);
    out.writeString(course_);
    out.writeInt(ownerId_);

    out.writeInts(members_);
    out.writeStrings(board_);
    out.writeInts(moderators_);
}

void Group::read(BinaryReader& in) {
    name_ = in.readString();
    course_ = in.readString();
    ownerId_ = in.readInt();

    members_ = in.readInts();
    board_ = in.readStrings();

    if (in.atEnd()) {
        moderators_.clear();
    }
    else {
        moderators_ = in.readInts();
    }
}
