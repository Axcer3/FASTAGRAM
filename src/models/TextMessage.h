#pragma once
#include "models/Message.h"

class TextMessage : public Message {
public:
    TextMessage() = default;
    TextMessage(int senderId, int receiverId, const std::string& body)
        : Message(senderId, receiverId), body_(body) {}

    std::string text() const override { return body_; }
    std::string kindName() const override { return "Text"; }
    int typeTag() const override;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string body_;
};
