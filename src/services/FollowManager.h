#pragma once
#include <vector>
#include "core/Result.h"
#include "models/Follow.h"
using namespace std;

class Services;

class FollowManager {
public:
    explicit FollowManager(Services& s) : s_(s) {}

    Result follow(int from, int to);
    Result unfollow(int from, int to);
    Result accept(int target, int requester);
    Result decline(int target, int requester);
    Result block(int from, int to);
    Result unblock(int from, int to);
    Result setMuted(int from, int to, bool on);
    Result setRestricted(int from, int to, bool on);
    void allowChat(int from, int to);

    bool isFollowing(int from, int to) const { return has(from, to, Relation::Following); }
    bool hasRequested(int from, int to) const { return has(from, to, Relation::Requested); }
    bool isBlocked(int from, int to) const { return has(from, to, Relation::Blocked); }
    bool blockedEither(int a, int b) const { return isBlocked(a, b) || isBlocked(b, a); }
    bool isMuted(int from, int to) const { return has(from, to, Relation::Muted); }
    bool isRestricted(int from, int to) const { return has(from, to, Relation::Restricted); }
    bool chatAllowed(int from, int to) const { return has(from, to, Relation::ChatAllowed); }

    vector<int> followers(int id) const;
    vector<int> following(int id) const;
    vector<int> requestsFor(int id) const;
    vector<int> blockedBy(int id) const;
    int followerCount(int id) const { return (int)followers(id).size(); }
    int followingCount(int id) const { return (int)following(id).size(); }

    void removeAllFor(int userId);
    void save();

private:
    bool has(int from, int to, Relation r) const;
    Follow* find(int from, int to, Relation r) const;
    void erase(int from, int to, Relation r);
    void add(int from, int to, Relation r);
    vector<int> collect(int id, Relation r, bool incoming) const;

    Services& s_;
};   