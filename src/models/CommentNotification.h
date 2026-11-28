#pragma once
#include "models/Notification.h"

class CommentNotification : public Notification {
public:
    CommentNotification() = default;
    CommentNotification(int recipientId, int actorId, int postId, const std::string& snippet, bool isReply)
        : Notification(recipientId, actorId), postId_(postId), snippet_(snippet), reply_(isReply) {}

    std::string text(const std::string& actorName) const override;
    NotificationTarget target() const override { return NotificationTarget::Post; }
    int postId() const override { return postId_; }
    std::string tag() const override { return "COMMENT"; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    int postId_ = 0;
    std::string snippet_;
    bool reply_ = false;
};
