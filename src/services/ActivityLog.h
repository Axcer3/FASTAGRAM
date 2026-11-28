#pragma once
#include "services/TextLog.h"

// activity.log: one line per important action, newest at the bottom (N3).
class ActivityLog : public TextLog {
public:
    explicit ActivityLog(std::string path) : TextLog(std::move(path)) {}

    void record(int userId, const std::string& action) const;
    std::vector<std::string> forUser(int userId, std::size_t maxLines = 100) const;
};
