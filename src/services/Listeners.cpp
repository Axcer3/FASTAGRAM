#include "services/Listeners.h"

#include "core/Time.h"

void ActivityLogListener::onEvent(const Event& e) {
    if (e.userId > 0) log_.record(e.userId, e.text);
    else log_.append(Time::now().format() + " | " + (e.source.empty() ? "system" : e.source) + " | " + e.text);
}

void ModerationLogListener::onEvent(const Event& e) {
    if (e.type != EventType::Moderation) return;
    log_.append(Time::now().format() + " | admin#" + std::to_string(e.userId) + " | " + e.text);
}
