#pragma once
using namespace std;

class UsageTracker
{
public:
    void add(double seconds)
    {
        seconds_ += seconds;
        sinceReminder_ += seconds;
    }
    int minutes() const { return (int)(seconds_ / 60.0); }

    bool reminderDue(int everyMinutes)
    {
        if (everyMinutes <= 0 || sinceReminder_ < everyMinutes * 60.0)
            return false;
        sinceReminder_ = 0;
        return true;
    }
    void resetReminder() { sinceReminder_ = 0; }

private:
    double seconds_ = 0;
    double sinceReminder_ = 0;
};