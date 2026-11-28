#pragma once
#include "models/Notification.h"

using namespace std;
class FollowNotification : public Notification {
public:
    FollowNotification() = default;
    FollowNotification(int recipientId, int actorId, bool request)
        : Notification(recipientId, actorId), request_(request) {}

    string text(const string& actorName) const override;
    NotificationTarget target() const override { return NotificationTarget::Profile; }
    string tag() const override { return request_ ? "REQUEST" : "FOLLOW"; }
    bool isRequest() const { return request_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter &out) const override;
    void readExtra(BinaryReader &in) override;

private:
    bool request_ = false;
};
