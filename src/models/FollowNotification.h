#pragma once
#include "models/Notification.h"

// "X started following you" or, for private accounts, "X requested to follow you".
class FollowNotification : public Notification {
public:
    FollowNotification() = default;
    FollowNotification(int recipientId, int actorId, bool request)
        : Notification(recipientId, actorId), request_(request) {}

    std::string text(const std::string& actorName) const override;
    NotificationTarget target() const override { return NotificationTarget::Profile; }
    std::string tag() const override { return request_ ? "REQUEST" : "FOLLOW"; }
    bool isRequest() const { return request_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    bool request_ = false;
};
