#pragma once
#include "models/Message.h"

using namespace std;
// A post shared into a chat (I4), with an optional note.
class ShareMessage : public Message {
public:
    ShareMessage() = default;
    ShareMessage(int senderId, int receiverId, int postId, const string& note) : Message(senderId, receiverId), postId_(postId), note_(note) {}

    string text() const override;
    string kindName() const override { return "Shared post"; }
    int sharedPostId() const override { return postId_; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter &out) const override;
    void readExtra(BinaryReader &in) override;

private:
    int postId_ = 0;
    string note_;
};
