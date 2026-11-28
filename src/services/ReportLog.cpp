#include "services/ReportLog.h"
#include "core/TextUtil.h"
#include "core/Time.h"
using namespace std;

Result ReportLog::report(int reporterId, const string& kind, int targetId,
                         const string& reason) const {
    if (reporterId == 0) return Result::failure("Log in to report content.");

    string tag = kind + "#" + to_string(targetId);
    string check = "| user#" + to_string(reporterId) + " | " + tag + " |";

    vector<string> all = lines();
    for (int i = 0; i < (int)all.size(); i++) {
        if (all[i].find(check) != string::npos)
            return Result::failure("You already reported this.");
    }

    append(Time::now().format() + " | user#" + to_string(reporterId) + " | " + tag + " | " +
           TextUtil::trim(reason));
    return Result::success("Thanks - your report was recorded.");
}

int ReportLog::countFor(const string& kind, int targetId) const {
    string tag = "| " + kind + "#" + to_string(targetId) + " |";
    int n = 0;
    vector<string> all = lines();
    for (int i = 0; i < (int)all.size(); i++) {
        if (all[i].find(tag) != string::npos)
            ++n;
    }
    return n;
}   