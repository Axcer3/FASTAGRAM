#pragma once
#include <memory>
#include <string>
#include <vector>

#include "models/Notification.h"

class Services;

// Creates, filters and clears notifications (N1, N2).
class NotificationManager {
public:
    explicit NotificationManager(Services& s) : s_(s) {}

    // Stores the notification unless it is pointless: to yourself, to a missing account,
    // across a block, or an exact duplicate of an unread like.
    void push(std::unique_ptr<Notification> n);

    std::vector<Notification*> forUser(int userId) const;   // newest first
    int unreadCount(int userId) const;
    void markRead(int notificationId);
    void markAllRead(int userId);
    std::string describe(const Notification& n) const;      // full sentence with the actor's name

    void removeLike(int postId, int actorId);
    void removeForPost(int postId);
    void removeRequestFrom(int recipientId, int actorId);   // follow-request notice after accept/decline
    void removeBetween(int a, int b);                       // used when blocking
    void removeAllFor(int userId);
    void save();

private:
    Services& s_;
};
