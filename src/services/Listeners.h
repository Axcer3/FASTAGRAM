#pragma once
#include <map>

#include "core/EventBus.h"
#include "services/ActivityLog.h"
#include "services/TextLog.h"

// Writes every event as one line of activity.log.
class ActivityLogListener : public Listener {
public:
    explicit ActivityLogListener(const ActivityLog& log) : log_(log) {}
    void onEvent(const Event& e) override;
private:
    const ActivityLog& log_;
};

// Keeps a separate audit trail (moderation.log) of what administrators remove.
class ModerationLogListener : public Listener {
public:
    explicit ModerationLogListener(const TextLog& log) : log_(log) {}
    void onEvent(const Event& e) override;
private:
    const TextLog& log_;
};

// Counts events by type (used by the "export my data" summary and by tests).
class EventCounter : public Listener {
public:
    void onEvent(const Event& e) override { ++counts_[e.type]; }
    int count(EventType t) const { auto it = counts_.find(t); return it == counts_.end() ? 0 : it->second; }
private:
    std::map<EventType, int> counts_;
};
