#pragma once
#include <string>
#include <vector>

#include "core/Result.h"
#include "models/Group.h"

class Services;

// Study groups (X6).
class GroupManager {
public:
    explicit GroupManager(Services& s) : s_(s) {}

    Result create(const std::string& name, const std::string& course, int ownerId);
    Result join(int groupId, int userId);
    Result leave(int groupId, int userId);
    Result post(int groupId, int userId, const std::string& text);

    // Role-based actions: each checks what the acting person's role allows.
    Result setModerator(int groupId, int actorId, int targetId, bool on);   // Owner only
    Result removeMember(int groupId, int actorId, int targetId);            // Owner, or Moderator for plain members
    Result deleteMessage(int groupId, int actorId, std::size_t index);      // Owner or Moderator

    Group* find(int id) const;
    std::vector<Group*> all() const;
    std::vector<Group*> forUser(int userId) const;

    void removeAllFor(int userId);  // leaves every group; groups the user owned are deleted
    void save();

private:
    Services& s_;
};
