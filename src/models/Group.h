#pragma once
#include <string>
#include <vector>

#include "models/Entity.h"
#include "models/GroupRole.h"

// A study group (X6): members, a small message board and a role for each member
// (Owner, Moderator or Member) that decides what they are allowed to do.
class Group : public Entity {
public:
    Group() = default;
    Group(const std::string& name, const std::string& course, int ownerId);

    int typeTag() const override;

    const std::string& name() const { return name_; }
    const std::string& course() const { return course_; }
    int ownerId() const { return ownerId_; }
    const std::vector<int>& members() const { return members_; }
    const std::vector<std::string>& board() const { return board_; }
    const std::vector<int>& moderators() const { return moderators_; }

    // --- roles -----------------------------------------------------------------
    RoleType roleOf(int userId) const;                     // Member for anyone who is not Owner/Moderator
    const GroupRole& permissionsOf(int userId) const { return GroupRole::of(roleOf(userId)); }
    bool setModerator(int userId, bool on);                // false when the person is not a plain member
    bool deleteBoardMessage(std::size_t index);

    bool addMember(int userId);      // false if already a member
    bool removeMember(int userId);
    bool isMember(int userId) const;
    void postToBoard(const std::string& authorName, const std::string& text);

    void write(BinaryWriter& out) const override;
    void read(BinaryReader& in) override;

private:
    std::string name_;
    std::string course_;
    int ownerId_ = 0;
    std::vector<int> members_;
    std::vector<std::string> board_;
    std::vector<int> moderators_;
};
