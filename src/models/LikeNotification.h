#pragma once
#include "models/Notification.h"

using namespace std;
class LikeNotification : public Notification {
public:
    LikeNotification() = default;
    LikeNotification(int recipientId, int actorId, int postId)
        : Notification(recipientId, actorId), postId_(postId) {}

    string text(const string& actorName) const override { return actorName + " liked your post."; }
    NotificationTarget target() const override { return NotificationTarget::Post; }
    int postId() const override { return postId_; }
    string tag() const override { return "LIKE"; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter &out) const override;
    void readExtra(BinaryReader &in) override;

private:
    int postId_ = 0;
};
