#include "services/NotificationManager.h"

#include <algorithm>

#include "models/FollowNotification.h"
#include "models/LikeNotification.h"
#include "services/Services.h"

void NotificationManager::save() { s_.notificationRepo().save(); }

void NotificationManager::push(std::unique_ptr<Notification> n) {
    if (!n) return;
    if (n->recipientId() == n->actorId()) return;
    if (!s_.users().byId(n->recipientId())) return;
    if (s_.follows().blockedEither(n->recipientId(), n->actorId())) return;
    if (dynamic_cast<LikeNotification*>(n.get())) {
        for (const auto& e : s_.notificationRepo().items())
            if (e->recipientId() == n->recipientId() && e->actorId() == n->actorId() &&
                e->postId() == n->postId() && e->tag() == n->tag())
                return;
    }
    s_.notificationRepo().add(std::move(n));
    save();
}

std::vector<Notification*> NotificationManager::forUser(int userId) const {
    std::vector<Notification*> out;
    for (const auto& n : s_.notificationRepo().items())
        if (n->recipientId() == userId) out.push_back(n.get());
    std::sort(out.begin(), out.end(), [](const Notification* a, const Notification* b) {
        return a->createdAt() != b->createdAt() ? a->createdAt() > b->createdAt() : a->id() > b->id();
    });
    return out;
}

int NotificationManager::unreadCount(int userId) const {
    int n = 0;
    for (const auto& x : s_.notificationRepo().items())
        if (x->recipientId() == userId && !x->read()) ++n;
    return n;
}

void NotificationManager::markRead(int notificationId) {
    if (Notification* n = s_.notificationRepo().find(notificationId)) {
        n->markRead();
        save();
    }
}

void NotificationManager::markAllRead(int userId) {
    for (const auto& n : s_.notificationRepo().items())
        if (n->recipientId() == userId) n->markRead();
    save();
}

std::string NotificationManager::describe(const Notification& n) const {
    return n.text(s_.users().nameOf(n.actorId()));
}

void NotificationManager::removeLike(int postId, int actorId) {
    s_.notificationRepo().removeIf([&](const Notification& n) {
        return n.actorId() == actorId && n.postId() == postId && n.tag() == "LIKE";
    });
    save();
}

void NotificationManager::removeForPost(int postId) {
    s_.notificationRepo().removeIf([&](const Notification& n) { return n.postId() == postId; });
    save();
}

void NotificationManager::removeRequestFrom(int recipientId, int actorId) {
    s_.notificationRepo().removeIf([&](const Notification& n) {
        return n.recipientId() == recipientId && n.actorId() == actorId && n.tag() == "REQUEST";
    });
    save();
}

void NotificationManager::removeBetween(int a, int b) {
    s_.notificationRepo().removeIf([&](const Notification& n) {
        return (n.recipientId() == a && n.actorId() == b) || (n.recipientId() == b && n.actorId() == a);
    });
    save();
}

void NotificationManager::removeAllFor(int userId) {
    s_.notificationRepo().removeIf(
        [&](const Notification& n) { return n.recipientId() == userId || n.actorId() == userId; });
    save();
}
