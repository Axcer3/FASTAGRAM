#pragma once
#include <iosfwd>
#include <string>

// A point in time (seconds since the Unix epoch) with friendly labels.
class Time {
public:
    Time() : secs_(0) {}
    explicit Time(long long secs) : secs_(secs) {}

    static Time now();

    long long seconds() const { return secs_; }
    bool isSet() const { return secs_ != 0; }

    std::string label() const;    // "just now", "5m", "3h", "2d", "12 Nov"
    std::string format() const;   // "2026-11-19 14:27"
    std::string dayKey() const;   // "2026-11-19"
    long long dayNumber() const;  // whole days since the epoch

    Time plusSeconds(long long s) const { return Time(secs_ + s); }
    Time plusMinutes(long long m) const { return Time(secs_ + m * 60); }
    Time plusHours(long long h) const { return Time(secs_ + h * 3600); }
    Time plusDays(long long d) const { return Time(secs_ + d * 86400); }

    long long operator-(const Time& o) const { return secs_ - o.secs_; }
    bool operator<(const Time& o) const { return secs_ < o.secs_; }
    bool operator>(const Time& o) const { return secs_ > o.secs_; }
    bool operator<=(const Time& o) const { return secs_ <= o.secs_; }
    bool operator>=(const Time& o) const { return secs_ >= o.secs_; }
    bool operator==(const Time& o) const { return secs_ == o.secs_; }
    bool operator!=(const Time& o) const { return secs_ != o.secs_; }

    friend std::ostream& operator<<(std::ostream& os, const Time& t);

private:
    long long secs_;
};
