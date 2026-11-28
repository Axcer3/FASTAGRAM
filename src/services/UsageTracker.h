#pragma once

// Counts time spent in the app so it can show a usage reminder (T5).
class UsageTracker {
public:
    void add(double seconds) { seconds_ += seconds; sinceReminder_ += seconds; }
    int minutes() const { return static_cast<int>(seconds_ / 60.0); }

    // True once every `everyMinutes` minutes of use; 0 disables reminders.
    bool reminderDue(int everyMinutes) {
        if (everyMinutes <= 0 || sinceReminder_ < everyMinutes * 60.0) return false;
        sinceReminder_ = 0;
        return true;
    }
    void resetReminder() { sinceReminder_ = 0; }

private:
    double seconds_ = 0;
    double sinceReminder_ = 0;
};
