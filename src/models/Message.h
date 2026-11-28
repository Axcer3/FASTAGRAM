#pragma once
#include <string>

#include "core/Time.h"
#include "models/Entity.h"

enum class MessageStatus { Sent = 0, Delivered = 1, Seen = 2 };

// Abstract direct message between two accounts.
class Message : public Entity {
public:
    Message() = default;
    Message(int senderId, int receiverId);

    virtual std::string text() const = 0;      // what the chat bubble shows
    virtual std::string kindName() const = 0;
    virtual int sharedPostId() const { return 0; }

    int senderId() const { return senderId_; }
    int receiverId() const { return receiverId_; }
    const Time& sentAt() const { return sentAt_; }
    MessageStatus status() const { return status_; }
    const std::string& reaction() const { return reaction_; }

    bool involves(int a, int b) const;                  // message between these two accounts
    void markDelivered();                               // status only ever moves forward
    void markSeen();
    void react(const std::string& r) { reaction_ = r; }
    std::string statusLabel() const;

    void write(BinaryWriter& out) const final;
    void read(BinaryReader& in) final;

protected:
    virtual void writeExtra(BinaryWriter&) const {}
    virtual void readExtra(BinaryReader&) {}

private:
    int senderId_ = 0;
    int receiverId_ = 0;
    Time sentAt_;
    MessageStatus status_ = MessageStatus::Sent;
    std::string reaction_;
};
