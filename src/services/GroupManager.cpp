#include "services/GroupManager.h"
#include "core/TextUtil.h"
#include "services/Services.h"
using namespace std;

void GroupManager::save()
{
    s_.groupRepo().save();
}

Group *GroupManager::find(int id) const
{
    return s_.groupRepo().find(id);
}

Result GroupManager::create(const string &name, const string &course, int ownerId)
{
    string n = TextUtil::trim(name);
    if (n.empty() || n.size() > 30)
        return Result::failure("Group name: 1-30 characters.");

    auto &items = s_.groupRepo().items();
    for (int i = 0; i < (int)items.size(); i++)
    {
        if (TextUtil::lower(items[i]->name()) == TextUtil::lower(n))
            return Result::failure("A group with that name exists.");
    }

    s_.groupRepo().add(make_unique<Group>(n, TextUtil::trim(course), ownerId));
    s_.events().activity(ownerId, "created study group " + n);
    save();
    return Result::success("Group created.");
}

Result GroupManager::join(int groupId, int userId)
{
    Group *g = find(groupId);
    if (!g)
        return Result::failure("Group not found.");
    if (!g->addMember(userId))
        return Result::failure("You are already a member.");
    s_.events().activity(userId, "joined group " + g->name());
    save();
    return Result::success("Joined " + g->name());
}

Result GroupManager::leave(int groupId, int userId)
{
    Group *g = find(groupId);
    if (!g)
        return Result::failure("Group not found.");
    if (g->permissionsOf(userId).canCloseGroup() && g->isMember(userId))
    {
        s_.groupRepo().remove(groupId);
        save();
        return Result::success("Group closed.");
    }
    if (!g->removeMember(userId))
        return Result::failure("You are not a member.");
    save();
    return Result::success("Left the group.");
}

Result GroupManager::post(int groupId, int userId, const string &text)
{
    Group *g = find(groupId);
    if (!g || !g->isMember(userId))
        return Result::failure("Join the group to post.");
    if (!g->permissionsOf(userId).canPost())
        return Result::failure("Your role cannot post here.");
    string t = TextUtil::trim(text);
    if (t.empty())
        return Result::failure("Write something first.");
    g->postToBoard(s_.users().nameOf(userId), TextUtil::truncate(t, 200));
    save();
    return Result::success();
}

Result GroupManager::setModerator(int groupId, int actorId, int targetId, bool on)
{
    Group *g = find(groupId);
    if (!g || !g->isMember(actorId))
        return Result::failure("Group not found.");
    if (!g->permissionsOf(actorId).canPromote())
        return Result::failure("Only the owner can change moderators.");
    if (!g->setModerator(targetId, on))
        return Result::failure(on ? "That person cannot be made a moderator." : "That person is not a moderator.");

    string msg = string(on ? "made " : "removed moderator ") + s_.users().handleOf(targetId) +
                 (on ? " a moderator of " : " in ") + g->name();
    s_.events().publish(Event::groupRole(actorId, groupId, msg));
    save();
    return Result::success(on ? "Now a moderator." : "No longer a moderator.");
}

Result GroupManager::removeMember(int groupId, int actorId, int targetId)
{
    Group *g = find(groupId);
    if (!g || !g->isMember(actorId))
        return Result::failure("Group not found.");
    if (!g->isMember(targetId))
        return Result::failure("That person is not in the group.");
    if (actorId == targetId)
        return Result::failure("Use Leave to leave the group.");
    if (!g->permissionsOf(actorId).canRemove(g->roleOf(targetId)))
        return Result::failure("Your role cannot remove that person.");
    g->removeMember(targetId);
    s_.events().publish(Event::groupRole(actorId, groupId, "removed " + s_.users().handleOf(targetId) + " from " + g->name()));
    save();
    return Result::success("Removed from the group.");
}

Result GroupManager::deleteMessage(int groupId, int actorId, size_t index)
{
    Group *g = find(groupId);
    if (!g || !g->isMember(actorId))
        return Result::failure("Group not found.");
    if (!g->permissionsOf(actorId).canDeleteMessages())
        return Result::failure("Only the owner or a moderator can delete messages.");
    if (!g->deleteBoardMessage(index))
        return Result::failure("Message not found.");
    s_.events().publish(Event::groupRole(actorId, groupId, "deleted a board message in " + g->name()));
    save();
    return Result::success("Message deleted.");
}

vector<Group *> GroupManager::all() const
{
    vector<Group *> out;
    auto &items = s_.groupRepo().items();
    for (int i = 0; i < (int)items.size(); i++)
        out.push_back(items[i].get());

    // Bubble sort by name (ascending)
    for (int i = 0; i < (int)out.size(); i++)
    {
        for (int j = 0; j < (int)out.size() - 1 - i; j++)
        {
            if (out[j]->name() > out[j + 1]->name())
                swap(out[j], out[j + 1]);
        }
    }
    return out;
}

vector<Group *> GroupManager::forUser(int userId) const
{
    vector<Group *> groups = all();
    vector<Group *> out;
    for (int i = 0; i < (int)groups.size(); i++)
        if (groups[i]->isMember(userId))
            out.push_back(groups[i]);
    return out;
}
void GroupManager::removeAllFor(int userId)
{
    s_.groupRepo().removeIf([&](const Group &g)
                            { return g.ownerId() == userId; });
    auto &items = s_.groupRepo().items();
    for (int i = 0; i < (int)items.size(); i++)
        items[i]->removeMember(userId);
    save();
}