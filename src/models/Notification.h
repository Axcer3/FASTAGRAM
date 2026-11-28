#pragma once
#include <string>

#include "core/Time.h"
#include "models/Entity.h"

enum class NotificationTarget { None, Post, Profile, Chat };

// Abstract notification. Each subclass words itself and says which screen it opens.
class Notification : public Entity {
public:
    Notification() = default;
    Notification(int recipientId, int actorId);

    virtual std::string text(const std::string& actorName) const = 0;
    virtual NotificationTarget target() const = 0;
    virtual int postId() const { return 0; }        // post this refers to (0 = none)
    virtual std::string tag() const = 0;            // short label for the list icon

    int targetId() const;  // post id for Post, actor id for Profile/Chat
    int recipientId() const { return recipientId_; }
    int actorId() const { return actorId_; }
    const Time& createdAt() const { return createdAt_; }
    bool read() const { return read_; }
    void markRead() { read_ = true; }

    void write(BinaryWriter& out) const final;
    void read(BinaryReader& in) final;

protected:
    virtual void writeExtra(BinaryWriter&) const {}
    virtual void readExtra(BinaryReader&) {}

private:
    int recipientId_ = 0;
    int actorId_ = 0;
    Time createdAt_;
    bool read_ = false;
};
