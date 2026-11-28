#include "services/GroupManager.h"

#include <algorithm>

#include "core/TextUtil.h"
#include "services/Services.h"

void GroupManager::save() { s_.groupRepo().save(); }

Group* GroupManager::find(int id) const { return s_.groupRepo().find(id); }

Result GroupManager::create(const std::string& name, const std::string& course, int ownerId) {
    std::string n = TextUtil::trim(name);
    if (n.empty() || n.size() > 30) return Result::failure("Group name: 1-30 characters.");
    for (const auto& g : s_.groupRepo().items())
        if (TextUtil::lower(g->name()) == TextUtil::lower(n)) return Result::failure("A group with that name exists.");
    s_.groupRepo().add(std::make_unique<Group>(n, TextUtil::trim(course), ownerId));
    s_.events().activity(ownerId, "created study group " + n);
    save();
    return Result::success("Group created.");
}

Result GroupManager::join(int groupId, int userId) {
    Group* g = find(groupId);
    if (!g) return Result::failure("Group not found.");
    if (!g->addMember(userId)) return Result::failure("You are already a member.");
    s_.events().activity(userId, "joined group " + g->name());
    save();
    return Result::success("Joined " + g->name());
}

Result GroupManager::leave(int groupId, int userId) {
    Group* g = find(groupId);
    if (!g) return Result::failure("Group not found.");
    if (g->permissionsOf(userId).canCloseGroup() && g->isMember(userId)) {
        s_.groupRepo().remove(groupId);
        save();
        return Result::success("Group closed.");
    }
    if (!g->removeMember(userId)) return Result::failure("You are not a member.");
    save();
    return Result::success("Left the group.");
}

Result GroupManager::post(int groupId, int userId, const std::string& text) {
    Group* g = find(groupId);
    if (!g || !g->isMember(userId)) return Result::failure("Join the group to post.");
    if (!g->permissionsOf(userId).canPost()) return Result::failure("Your role cannot post here.");
    std::string t = TextUtil::trim(text);
    if (t.empty()) return Result::failure("Write something first.");
    g->postToBoard(s_.users().nameOf(userId), TextUtil::truncate(t, 200));
    save();
    return Result::success();
}

Result GroupManager::setModerator(int groupId, int actorId, int targetId, bool on) {
    Group* g = find(groupId);
    if (!g || !g->isMember(actorId)) return Result::failure("Group not found.");
    if (!g->permissionsOf(actorId).canPromote()) return Result::failure("Only the owner can change moderators.");
    if (!g->setModerator(targetId, on)) return Result::failure(on ? "That person cannot be made a moderator." : "That person is not a moderator.");
    s_.events().publish(Event::groupRole(actorId, groupId, std::string(on ? "made " : "removed moderator ") + s_.users().handleOf(targetId) +
                                                               (on ? " a moderator of " : " in ") + g->name()));
    save();
    return Result::success(on ? "Now a moderator." : "No longer a moderator.");
}

Result GroupManager::removeMember(int groupId, int actorId, int targetId) {
    Group* g = find(groupId);
    if (!g || !g->isMember(actorId)) return Result::failure("Group not found.");
    if (!g->isMember(targetId)) return Result::failure("That person is not in the group.");
    if (actorId == targetId) return Result::failure("Use Leave to leave the group.");
    if (!g->permissionsOf(actorId).canRemove(g->roleOf(targetId)))
        return Result::failure("Your role cannot remove that person.");
    g->removeMember(targetId);
    s_.events().publish(Event::groupRole(actorId, groupId, "removed " + s_.users().handleOf(targetId) + " from " + g->name()));
    save();
    return Result::success("Removed from the group.");
}

Result GroupManager::deleteMessage(int groupId, int actorId, std::size_t index) {
    Group* g = find(groupId);
    if (!g || !g->isMember(actorId)) return Result::failure("Group not found.");
    if (!g->permissionsOf(actorId).canDeleteMessages()) return Result::failure("Only the owner or a moderator can delete messages.");
    if (!g->deleteBoardMessage(index)) return Result::failure("Message not found.");
    s_.events().publish(Event::groupRole(actorId, groupId, "deleted a board message in " + g->name()));
    save();
    return Result::success("Message deleted.");
}

std::vector<Group*> GroupManager::all() const {
    std::vector<Group*> out;
    for (const auto& g : s_.groupRepo().items()) out.push_back(g.get());
    std::sort(out.begin(), out.end(), [](const Group* a, const Group* b) { return a->name() < b->name(); });
    return out;
}

std::vector<Group*> GroupManager::forUser(int userId) const {
    std::vector<Group*> out;
    for (Group* g : all())
        if (g->isMember(userId)) out.push_back(g);
    return out;
}

void GroupManager::removeAllFor(int userId) {
    s_.groupRepo().removeIf([&](const Group& g) { return g.ownerId() == userId; });
    for (const auto& g : s_.groupRepo().items()) g->removeMember(userId);
    save();
}
