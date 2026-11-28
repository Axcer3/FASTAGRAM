#include "services/ActivityLog.h"

#include "core/Time.h"

void ActivityLog::record(int userId, const std::string& action) const {
    append(Time::now().format() + " | user#" + std::to_string(userId) + " | " + action);
}

std::vector<std::string> ActivityLog::forUser(int userId, std::size_t maxLines) const {
    std::string needle = "| user#" + std::to_string(userId) + " |";
    std::vector<std::string> out;
    for (const auto& line : lines())
        if (line.find(needle) != std::string::npos) out.push_back(line);
    if (out.size() > maxLines) out.erase(out.begin(), out.end() - static_cast<long>(maxLines));
    return out;
}
