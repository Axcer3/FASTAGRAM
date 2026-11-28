#pragma once
#include <string>
#include <vector>
#include "models/Entity.h"
#include "models/GroupRole.h"
using namespace std;

class Group : public Entity {
public:
    Group() = default;
    Group(const string& name, const string& course, int ownerId);

    int typeTag() const override;

    const string& name() const { return name_; }
    const string& course() const { return course_; }
    int ownerId() const { return ownerId_; }
    const vector<int>& members() const { return members_; }
    const vector<string>& board() const { return board_; }
    const vector<int>& moderators() const { return moderators_; }

    RoleType roleOf(int userId) const;
    const GroupRole& permissionsOf(int userId) const { return GroupRole::of(roleOf(userId)); }
    bool setModerator(int userId, bool on);
    bool deleteBoardMessage(size_t index);

    bool addMember(int userId);
    bool removeMember(int userId);
    bool isMember(int userId) const;
    void postToBoard(const string& authorName, const string& text);

    void write(BinaryWriter& out) const override;
    void read(BinaryReader& in) override;

private:
    string name_;
    string course_;
    int ownerId_ = 0;
    vector<int> members_;
    vector<string> board_;
    vector<int> moderators_;
};   