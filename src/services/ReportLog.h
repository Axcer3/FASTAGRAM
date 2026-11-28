#pragma once
#include "core/Result.h"
#include "services/TextLog.h"

// reports.txt: posts, comments and accounts that people reported (I5).
class ReportLog : public TextLog {
public:
    explicit ReportLog(std::string path) : TextLog(std::move(path)) {}

    Result report(int reporterId, const std::string& kind, int targetId, const std::string& reason) const;
    int countFor(const std::string& kind, int targetId) const;
};
