#pragma once
#include <algorithm>
#include <string>
#include <vector>

// Something that happened in the app. Managers publish events; they do not know (or care)
// who is listening. This is the Observer pattern: the activity log, the moderation log and
// any future feature subscribe to the bus instead of being called directly by screens.
enum class EventType { Activity, System, Moderation, LostFoundClaimed, GroupRoleChanged };

struct Event {
    EventType type = EventType::Activity;
    int userId = 0;          // who did it; 0 = the program itself
    int targetId = 0;        // post / comment / group the event is about, if any
    std::string source;      // for userId == 0: "system", "startup", ...
    std::string text;        // one human-readable line

    static Event activity(int user, const std::string& text, int target = 0) {
        return Event{EventType::Activity, user, target, "", text};
    }
    static Event system(const std::string& source, const std::string& text) {
        return Event{EventType::System, 0, 0, source, text};
    }
    static Event moderation(int adminId, const std::string& text, int target = 0) {
        return Event{EventType::Moderation, adminId, target, "", text};
    }
    static Event lostFoundClaimed(int user, int postId) {
        return Event{EventType::LostFoundClaimed, user, postId, "", "marked lost & found post #" + std::to_string(postId) + " as claimed"};
    }
    static Event groupRole(int user, int groupId, const std::string& text) {
        return Event{EventType::GroupRoleChanged, user, groupId, "", text};
    }
};

// Interface for anything that wants to hear about events.
class Listener {
public:
    virtual ~Listener() = default;
    virtual void onEvent(const Event& e) = 0;
};

// Delivers each published event to every subscribed listener, in subscription order.
// The bus does not own its listeners; a listener must unsubscribe before it is destroyed.
class EventBus {
public:
    void subscribe(Listener* l) {
        if (l && std::find(listeners_.begin(), listeners_.end(), l) == listeners_.end()) listeners_.push_back(l);
    }
    void unsubscribe(Listener* l) { listeners_.erase(std::remove(listeners_.begin(), listeners_.end(), l), listeners_.end()); }
    std::size_t listenerCount() const { return listeners_.size(); }

    void publish(const Event& e) const {
        auto snapshot = listeners_;  // a listener may (un)subscribe while handling an event
        for (Listener* l : snapshot) l->onEvent(e);
    }

    // Shorthands used by the managers.
    void activity(int userId, const std::string& text, int target = 0) const { publish(Event::activity(userId, text, target)); }
    void system(const std::string& source, const std::string& text) const { publish(Event::system(source, text)); }

private:
    std::vector<Listener*> listeners_;
};
