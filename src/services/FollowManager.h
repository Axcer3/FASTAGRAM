#pragma once
#include <vector>

#include "core/Result.h"
#include "models/Follow.h"

class Services;

// The social graph: follow, requests, block, mute, restrict and chat permissions.
class FollowManager {
public:
    explicit FollowManager(Services& s) : s_(s) {}

    Result follow(int from, int to);      // becomes a request when the target is private
    Result unfollow(int from, int to);    // also withdraws a pending request
    Result accept(int target, int requester);
    Result decline(int target, int requester);

    Result block(int from, int to);       // cuts every follow between the two
    Result unblock(int from, int to);
    Result setMuted(int from, int to, bool on);
    Result setRestricted(int from, int to, bool on);
    void allowChat(int from, int to);     // "from" accepted a message request from "to"

    bool isFollowing(int from, int to) const { return has(from, to, Relation::Following); }
    bool hasRequested(int from, int to) const { return has(from, to, Relation::Requested); }
    bool isBlocked(int from, int to) const { return has(from, to, Relation::Blocked); }
    bool blockedEither(int a, int b) const { return isBlocked(a, b) || isBlocked(b, a); }
    bool isMuted(int from, int to) const { return has(from, to, Relation::Muted); }
    bool isRestricted(int from, int to) const { return has(from, to, Relation::Restricted); }
    bool chatAllowed(int from, int to) const { return has(from, to, Relation::ChatAllowed); }

    std::vector<int> followers(int id) const;
    std::vector<int> following(int id) const;
    std::vector<int> requestsFor(int id) const;   // people waiting for id to accept them
    std::vector<int> blockedBy(int id) const;
    int followerCount(int id) const { return static_cast<int>(followers(id).size()); }
    int followingCount(int id) const { return static_cast<int>(following(id).size()); }

    void removeAllFor(int userId);
    void save();

private:
    bool has(int from, int to, Relation r) const;
    Follow* find(int from, int to, Relation r) const;
    void erase(int from, int to, Relation r);
    void add(int from, int to, Relation r);
    std::vector<int> collect(int id, Relation r, bool incoming) const;

    Services& s_;
};
