#pragma once
#include "models/Notification.h"

class MentionNotification : public Notification {
public:
    MentionNotification() = default;
    MentionNotification(int recipientId, int actorId, int postId)
        : Notification(recipientId, actorId), postId_(postId) {}

    std::string text(const std::string& actorName) const override { return actorName + " mentioned you in a post."; }
    NotificationTarget target() const override { return NotificationTarget::Post; }
    int postId() const override { return postId_; }
    std::string tag() const override { return "MENTION"; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    int postId_ = 0;
};
