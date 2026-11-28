#pragma once
#include <string>
#include "core/Time.h"
#include "models/Entity.h"
using namespace std;

enum class MessageStatus
{
    Sent = 0,
    Delivered = 1,
    Seen = 2
};

class Message : public Entity
{
public:
    Message() = default;
    Message(int senderId, int receiverId);

    virtual string text() const = 0;
    virtual string kindName() const = 0;
    virtual int sharedPostId() const { return 0; }

    int senderId() const { return senderId_; }
    int receiverId() const { return receiverId_; }
    const Time &sentAt() const { return sentAt_; }
    MessageStatus status() const { return status_; }
    const string &reaction() const { return reaction_; }

    bool involves(int a, int b) const;
    void markDelivered();
    void markSeen();
    void react(const string &r) { reaction_ = r; }
    string statusLabel() const;

    void write(BinaryWriter &out) const final;
    void read(BinaryReader &in) final;

protected:
    virtual void writeExtra(BinaryWriter &) const {}
    virtual void readExtra(BinaryReader &) {}

private:
    int senderId_ = 0;
    int receiverId_ = 0;
    Time sentAt_;
    MessageStatus status_ = MessageStatus::Sent;
    string reaction_;
};