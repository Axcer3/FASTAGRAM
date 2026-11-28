#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/Result.h"
#include "models/Message.h"

class Services;

// Direct messages: threads, delivery status, reactions, requests (M1-M6).
class MessageManager {
public:
    struct ChatSummary {
        int otherId;
        const Message* last;
        int unread;
        bool request;
    };

    explicit MessageManager(Services& s) : s_(s) {}

    Result sendText(int from, int to, const std::string& text);
    Result sendShare(int from, int to, int postId, const std::string& note);

    std::vector<Message*> thread(int a, int b) const;                  // oldest first
    std::vector<ChatSummary> chats(int userId, bool requests) const;   // newest conversation first
    int unreadCount(int userId) const;                                 // outside the requests folder
    int requestCount(int userId) const;
    bool isRequest(int viewer, int other) const;
    void markSeen(int viewer, int other);

    Result react(int messageId, int userId, const std::string& reaction);  // "" clears it
    Result unsend(int messageId, int userId);
    Result acceptRequest(int viewer, int other);
    Result declineRequest(int viewer, int other);

    void removeAllFor(int userId);
    void save();

private:
    Result validate(int from, int to) const;
    Result deliver(std::unique_ptr<Message> msg);

    Services& s_;
};
