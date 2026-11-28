#pragma once
#include "core/Result.h"
#include "services/TextLog.h"
using namespace std;
// reports.txt: posts, comments and accounts that people reported (I5).
class ReportLog : public TextLog {
public:
    explicit ReportLog(string path) : TextLog(move(path)) {}

    Result report(int reporterId, const string& kind, int targetId, const string& reason) const;
    int countFor(const string& kind, int targetId) const;
};
