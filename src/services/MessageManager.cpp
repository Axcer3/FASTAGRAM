#include "services/MessageManager.h"

#include <algorithm>
#include <map>

#include "core/TextUtil.h"
#include "models/MessageNotification.h"
#include "models/ShareMessage.h"
#include "models/TextMessage.h"
#include "services/Services.h"

void MessageManager::save() { s_.messageRepo().save(); }

Result MessageManager::validate(int from, int to) const {
    if (!s_.users().byId(from) || !s_.users().byId(to)) return Result::failure("Account not found.");
    if (from == to) return Result::failure("You cannot message yourself.");
    if (s_.follows().blockedEither(from, to)) return Result::failure("You cannot message this account.");
    return Result::success();
}

Result MessageManager::deliver(std::unique_ptr<Message> msg) {
    int from = msg->senderId();
    int to = msg->receiverId();
    Account* receiver = s_.users().byId(to);
    msg->markDelivered();
    Message* stored = s_.messageRepo().add(std::move(msg));
    s_.follows().allowChat(from, to);  // answering a request accepts it

    if (receiver->isBot()) {
        stored->markSeen();
        auto reply = std::make_unique<TextMessage>(to, from, s_.bot().reply(stored->text()));
        reply->markDelivered();
        s_.messageRepo().add(std::move(reply));
    } else {
        bool alreadyNotified = false;
        for (const auto* n : s_.notifications().forUser(to))
            if (!n->read() && n->actorId() == from && n->tag() == "MESSAGE") alreadyNotified = true;
        if (!alreadyNotified)
            s_.notifications().push(std::make_unique<MessageNotification>(to, from, isRequest(to, from)));
    }
    s_.events().activity(from, "sent a message to " + s_.users().handleOf(to));
    save();
    return Result::success("Sent.");
}

Result MessageManager::sendText(int from, int to, const std::string& text) {
    Result v = validate(from, to);
    if (!v) return v;
    std::string t = TextUtil::trim(text);
    if (t.empty()) return Result::failure("Type a message first.");
    if (t.size() > 500) return Result::failure("Messages are limited to 500 characters.");
    return deliver(std::make_unique<TextMessage>(from, to, t));
}

Result MessageManager::sendShare(int from, int to, int postId, const std::string& note) {
    Result v = validate(from, to);
    if (!v) return v;
    Post* p = s_.posts().find(postId);
    if (!p || !s_.feed().canView(*p, to) || !s_.feed().canView(*p, from))
        return Result::failure("This post cannot be shared with that person.");
    s_.events().activity(from, "shared post #" + std::to_string(postId));
    return deliver(std::make_unique<ShareMessage>(from, to, postId, TextUtil::trim(note)));
}

std::vector<Message*> MessageManager::thread(int a, int b) const {
    std::vector<Message*> out;
    for (const auto& m : s_.messageRepo().items())
        if (m->involves(a, b)) out.push_back(m.get());
    std::sort(out.begin(), out.end(), [](const Message* x, const Message* y) {
        return x->sentAt() != y->sentAt() ? x->sentAt() < y->sentAt() : x->id() < y->id();
    });
    return out;
}

bool MessageManager::isRequest(int viewer, int other) const {
    Account* o = s_.users().byId(other);
    if (!o || o->isBot()) return false;
    bool iSent = false, theySent = false;
    for (const auto& m : s_.messageRepo().items()) {
        if (m->senderId() == viewer && m->receiverId() == other) iSent = true;
        if (m->senderId() == other && m->receiverId() == viewer) theySent = true;
    }
    if (!theySent) return false;
    if (s_.follows().isRestricted(viewer, other)) return true;   // restricted people always land in requests
    if (iSent || s_.follows().isFollowing(viewer, other) || s_.follows().chatAllowed(viewer, other)) return false;
    return true;
}

std::vector<MessageManager::ChatSummary> MessageManager::chats(int userId, bool requests) const {
    std::map<int, ChatSummary> byOther;
    for (const auto& m : s_.messageRepo().items()) {
        if (m->senderId() != userId && m->receiverId() != userId) continue;
        int other = m->senderId() == userId ? m->receiverId() : m->senderId();
        if (s_.follows().blockedEither(userId, other) || !s_.users().byId(other)) continue;
        auto it = byOther.find(other);
        if (it == byOther.end()) it = byOther.emplace(other, ChatSummary{other, nullptr, 0, false}).first;
        ChatSummary& c = it->second;
        if (!c.last || m->sentAt() >= c.last->sentAt()) c.last = m.get();
        if (m->receiverId() == userId && m->status() != MessageStatus::Seen) ++c.unread;
    }
    std::vector<ChatSummary> out;
    for (auto& kv : byOther) {
        kv.second.request = isRequest(userId, kv.first);
        if (kv.second.request == requests) out.push_back(kv.second);
    }
    std::sort(out.begin(), out.end(), [](const ChatSummary& a, const ChatSummary& b) {
        return a.last->sentAt() > b.last->sentAt();
    });
    return out;
}

int MessageManager::unreadCount(int userId) const {
    int n = 0;
    for (const auto& c : chats(userId, false)) n += c.unread;
    return n;
}

int MessageManager::requestCount(int userId) const { return static_cast<int>(chats(userId, true).size()); }

void MessageManager::markSeen(int viewer, int other) {
    bool changed = false;
    for (const auto& m : s_.messageRepo().items())
        if (m->senderId() == other && m->receiverId() == viewer && m->status() != MessageStatus::Seen) {
            m->markSeen();
            changed = true;
        }
    for (auto* n : s_.notifications().forUser(viewer))
        if (n->actorId() == other && n->tag() == "MESSAGE" && !n->read()) n->markRead();
    if (changed) save();
    s_.notifications().save();
}

Result MessageManager::react(int messageId, int userId, const std::string& reaction) {
    Message* m = s_.messageRepo().find(messageId);
    if (!m || (m->senderId() != userId && m->receiverId() != userId)) return Result::failure("Message not found.");
    m->react(reaction);
    save();
    return Result::success();
}

Result MessageManager::unsend(int messageId, int userId) {
    Message* m = s_.messageRepo().find(messageId);
    if (!m || m->senderId() != userId) return Result::failure("You can only unsend your own messages.");
    s_.messageRepo().remove(messageId);
    save();
    return Result::success("Message unsent.");
}

Result MessageManager::acceptRequest(int viewer, int other) {
    if (!isRequest(viewer, other)) return Result::failure("No request to accept.");
    s_.follows().setRestricted(viewer, other, false);
    s_.follows().allowChat(viewer, other);
    return Result::success("Request accepted.");
}

Result MessageManager::declineRequest(int viewer, int other) {
    s_.messageRepo().removeIf([&](const Message& m) { return m.involves(viewer, other); });
    save();
    return Result::success("Request deleted.");
}

void MessageManager::removeAllFor(int userId) {
    s_.messageRepo().removeIf([&](const Message& m) { return m.senderId() == userId || m.receiverId() == userId; });
    save();
}
