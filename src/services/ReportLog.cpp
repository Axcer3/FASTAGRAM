#include "services/ReportLog.h"

#include "core/TextUtil.h"
#include "core/Time.h"

Result ReportLog::report(int reporterId, const std::string& kind, int targetId,
                         const std::string& reason) const {
    if (reporterId == 0) return Result::failure("Log in to report content.");
    std::string tag = kind + "#" + std::to_string(targetId);
    for (const auto& line : lines())
        if (line.find("| user#" + std::to_string(reporterId) + " | " + tag + " |") != std::string::npos)
            return Result::failure("You already reported this.");
    append(Time::now().format() + " | user#" + std::to_string(reporterId) + " | " + tag + " | " +
           TextUtil::trim(reason));
    return Result::success("Thanks - your report was recorded.");
}

int ReportLog::countFor(const std::string& kind, int targetId) const {
    std::string tag = "| " + kind + "#" + std::to_string(targetId) + " |";
    int n = 0;
    for (const auto& line : lines())
        if (line.find(tag) != std::string::npos) ++n;
    return n;
}
