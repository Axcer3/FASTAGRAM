#pragma once
#include <string>
#include <vector>
#include "core/Result.h"
#include "models/Group.h"
using namespace std;

class Services;

class GroupManager {
public:
    explicit GroupManager(Services& s) : s_(s) {}

    Result create(const string& name, const string& course, int ownerId);
    Result join(int groupId, int userId);
    Result leave(int groupId, int userId);
    Result post(int groupId, int userId, const string& text);

    Result setModerator(int groupId, int actorId, int targetId, bool on);
    Result removeMember(int groupId, int actorId, int targetId);
    Result deleteMessage(int groupId, int actorId, size_t index);

    Group* find(int id) const;
    vector<Group*> all() const;
    vector<Group*> forUser(int userId) const;

    void removeAllFor(int userId);
    void save();

private:
    Services& s_;
};   