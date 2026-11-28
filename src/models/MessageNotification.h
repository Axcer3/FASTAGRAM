#pragma once
#include "models/Notification.h"

class MessageNotification : public Notification {
public:
    MessageNotification() = default;
    MessageNotification(int recipientId, int actorId, bool request)
        : Notification(recipientId, actorId), request_(request) {}

    string text(const string& actorName) const override;
    NotificationTarget target() const override { return NotificationTarget::Chat; }
    string tag() const override { return "MESSAGE"; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter &out) const override;
    void readExtra(BinaryReader &in) override;

private:
    bool request_ = false;
};
