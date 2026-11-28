#pragma once
#include <string>
using namespace std;

enum class RoleType { Member, Moderator, Owner };

class GroupRole {
public:
    virtual ~GroupRole() = default;
    virtual RoleType type() const = 0;
    virtual string name() const = 0;
    virtual bool canPost() const { return true; }
    virtual bool canDeleteMessages() const { return false; }
    virtual bool canPromote() const { return false; }
    virtual bool canCloseGroup() const { return false; }
    virtual bool canRemove(RoleType target) const { return false; }

    static const GroupRole& of(RoleType t);
};

class MemberRole : public GroupRole {
public:
    RoleType type() const override { return RoleType::Member; }
    string name() const override { return "Member"; }
};

class ModeratorRole : public GroupRole {
public:
    RoleType type() const override { return RoleType::Moderator; }
    string name() const override { return "Moderator"; }
    bool canDeleteMessages() const override { return true; }
    bool canRemove(RoleType target) const override { return target == RoleType::Member; }
};

class OwnerRole : public GroupRole {
public:
    RoleType type() const override { return RoleType::Owner; }
    string name() const override { return "Owner"; }
    bool canDeleteMessages() const override { return true; }
    bool canPromote() const override { return true; }
    bool canCloseGroup() const override { return true; }
    bool canRemove(RoleType target) const override { return target != RoleType::Owner; }
};   