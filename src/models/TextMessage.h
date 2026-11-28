#pragma once
#include "models/Message.h"

using namespace std;
class TextMessage : public Message {
public:
    TextMessage() = default;
    TextMessage(int senderId, int receiverId, const string& body)
        : Message(senderId, receiverId), body_(body) {}

    string text() const override { return body_; }
    string kindName() const override { return "Text"; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter &out) const override;
    void readExtra(BinaryReader &in) override;

private:
    string body_;
};
