#pragma once
#include <string>
#include <vector>
using namespace std;

enum class EventType { Activity, System, Moderation, LostFoundClaimed, GroupRoleChanged };

struct Event {
    EventType type = EventType::Activity;
    int userId = 0;
    int targetId = 0;
    string source;
    string text;

    static Event activity(int user, const string& text, int target = 0) {
        return Event{EventType::Activity, user, target, "", text};
    }
    static Event system(const string& source, const string& text) {
        return Event{EventType::System, 0, 0, source, text};
    }
    static Event moderation(int adminId, const string& text, int target = 0) {
        return Event{EventType::Moderation, adminId, target, "", text};
    }
    static Event lostFoundClaimed(int user, int postId) {
        return Event{EventType::LostFoundClaimed, user, postId, "", "marked lost & found post #" + to_string(postId) + " as claimed"};
    }
    static Event groupRole(int user, int groupId, const string& text) {
        return Event{EventType::GroupRoleChanged, user, groupId, "", text};
    }
};

class Listener {
public:
    virtual ~Listener() = default;
    virtual void onEvent(const Event& e) = 0;
};

class EventBus {
public:
    void subscribe(Listener* l) {
        if (!l) return;
        for (int i = 0; i < (int)listeners_.size(); i++)
            if (listeners_[i] == l) return;
        listeners_.push_back(l);
    }

    void unsubscribe(Listener* l) {
        for (int i = 0; i < (int)listeners_.size(); i++) {
            if (listeners_[i] == l) {
                listeners_.erase(listeners_.begin() + i);
                return;
            }
        }
    }

    size_t listenerCount() const { return listeners_.size(); }

    void publish(const Event& e) const {
        vector<Listener*> snapshot = listeners_;
        for (int i = 0; i < (int)snapshot.size(); i++)
            snapshot[i]->onEvent(e);
    }

    void activity(int userId, const string& text, int target = 0) const {
        publish(Event::activity(userId, text, target));
    }
    void system(const string& source, const string& text) const {
        publish(Event::system(source, text));
    }

private:
    vector<Listener*> listeners_;
};   