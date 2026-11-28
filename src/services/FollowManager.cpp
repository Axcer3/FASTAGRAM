#include "services/FollowManager.h"
#include "models/FollowNotification.h"
#include "services/Services.h"
using namespace std;

Follow *FollowManager::find(int from, int to, Relation r) const
{
    auto &items = s_.followRepo().items();
    for (int i = 0; i < (int)items.size(); i++)
    {
        if (items[i]->matches(from, to, r))
            return items[i].get();
    }
    return nullptr;
}

bool FollowManager::has(int from, int to, Relation r) const
{
    return find(from, to, r) != nullptr;
}

void FollowManager::add(int from, int to, Relation r)
{
    if (!has(from, to, r))
        s_.followRepo().add(make_unique<Follow>(from, to, r));
}

void FollowManager::erase(int from, int to, Relation r)
{
    s_.followRepo().removeIf([&](const Follow &f)
                             { return f.matches(from, to, r); });
}

void FollowManager::save()
{
    s_.followRepo().save();
}

Result FollowManager::follow(int from, int to)
{
    Account *target = s_.users().byId(to);
    if (!target || !s_.users().byId(from))
        return Result::failure("Account not found.");
    if (from == to)
        return Result::failure("You cannot follow yourself.");
    if (blockedEither(from, to))
        return Result::failure("You cannot follow this account.");
    if (isFollowing(from, to) || hasRequested(from, to))
        return Result::failure("Already following.");

    bool request = target->isPrivate();
    add(from, to, request ? Relation::Requested : Relation::Following);
    s_.notifications().push(make_unique<FollowNotification>(to, from, request));
    s_.events().activity(from, (request ? "requested to follow @" : "followed @") + target->username());
    save();
    return Result::success(request ? "Follow request sent." : "Following @" + target->username());
}

Result FollowManager::unfollow(int from, int to)
{
    bool had = has(from, to, Relation::Following) || has(from, to, Relation::Requested);
    if (!had)
        return Result::failure("You are not following this account.");
    erase(from, to, Relation::Following);
    erase(from, to, Relation::Requested);
    s_.notifications().removeRequestFrom(to, from);
    s_.events().activity(from, "unfollowed " + s_.users().handleOf(to));
    save();
    return Result::success("Unfollowed.");
}

Result FollowManager::accept(int target, int requester)
{
    if (!hasRequested(requester, target))
        return Result::failure("No pending request.");
    erase(requester, target, Relation::Requested);
    add(requester, target, Relation::Following);
    s_.notifications().removeRequestFrom(target, requester);
    s_.events().activity(target, "accepted follow request from " + s_.users().handleOf(requester));
    save();
    return Result::success("Request accepted.");
}

Result FollowManager::decline(int target, int requester)
{
    if (!hasRequested(requester, target))
        return Result::failure("No pending request.");
    erase(requester, target, Relation::Requested);
    s_.notifications().removeRequestFrom(target, requester);
    save();
    return Result::success("Request declined.");
}

Result FollowManager::block(int from, int to)
{
    if (from == to)
        return Result::failure("You cannot block yourself.");
    if (!s_.users().byId(to))
        return Result::failure("Account not found.");

    Relation rels[] = {Relation::Following, Relation::Requested, Relation::Muted, Relation::Restricted};
    for (int i = 0; i < 4; i++)
    {
        erase(from, to, rels[i]);
        erase(to, from, rels[i]);
    }

    add(from, to, Relation::Blocked);
    s_.notifications().removeBetween(from, to);
    s_.events().activity(from, "blocked " + s_.users().handleOf(to));
    save();
    return Result::success("Blocked " + s_.users().handleOf(to));
}

Result FollowManager::unblock(int from, int to)
{
    if (!isBlocked(from, to))
        return Result::failure("Not blocked.");
    erase(from, to, Relation::Blocked);
    s_.events().activity(from, "unblocked " + s_.users().handleOf(to));
    save();
    return Result::success("Unblocked.");
}

Result FollowManager::setMuted(int from, int to, bool on)
{
    if (from == to)
        return Result::failure("You cannot mute yourself.");
    if (on)
        add(from, to, Relation::Muted);
    else
        erase(from, to, Relation::Muted);
    save();
    return Result::success(on ? "Muted - their posts are hidden from your feed." : "Unmuted.");
}

Result FollowManager::setRestricted(int from, int to, bool on)
{
    if (from == to)
        return Result::failure("You cannot restrict yourself.");
    if (on)
        add(from, to, Relation::Restricted);
    else
        erase(from, to, Relation::Restricted);
    save();
    return Result::success(on ? "Restricted - their comments and messages are limited." : "Restriction removed.");
}

void FollowManager::allowChat(int from, int to)
{
    if (!chatAllowed(from, to))
    {
        add(from, to, Relation::ChatAllowed);
        save();
    }
}

vector<int> FollowManager::collect(int id, Relation r, bool incoming) const
{
    vector<int> out;
    auto &items = s_.followRepo().items();
    for (int i = 0; i < (int)items.size(); i++)
    {
        if (items[i]->relation() != r)
            continue;
        if (incoming && items[i]->toId() == id)
            out.push_back(items[i]->fromId());
        if (!incoming && items[i]->fromId() == id)
            out.push_back(items[i]->toId());
    }
    return out;
}

vector<int> FollowManager::followers(int id) const { return collect(id, Relation::Following, true); }
vector<int> FollowManager::following(int id) const { return collect(id, Relation::Following, false); }
vector<int> FollowManager::requestsFor(int id) const { return collect(id, Relation::Requested, true); }
vector<int> FollowManager::blockedBy(int id) const { return collect(id, Relation::Blocked, false); }

void FollowManager::removeAllFor(int userId)
{
    s_.followRepo().removeIf([&](const Follow &f)
                             { return f.fromId() == userId || f.toId() == userId; });
    save();
}