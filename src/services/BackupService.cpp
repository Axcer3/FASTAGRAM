#include "services/BackupService.h"
#include <ctime>
#include <filesystem>
#include "services/Services.h"
using namespace std;
namespace fs = filesystem;

const char* kFiles[] = {"users.dat",         "posts.dat",   "comments.dat", "messages.dat",
                        "follows.dat",       "stories.dat", "notifications.dat", "groups.dat",
                        "config.txt",        "users_index.txt", "tags.txt", "activity.log", "reports.txt"};

string stamp() {
    time_t t = time(nullptr);
    tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[32];
    strftime(buf, sizeof buf, "%Y%m%d-%H%M%S", &tm);
    return buf;
}

void copyAll(const fs::path& from, const fs::path& to) {
    error_code ec;
    fs::create_directories(to, ec);
    for (int i = 0; i < 13; i++) {
        if (fs::exists(from / kFiles[i], ec))
            fs::copy_file(from / kFiles[i], to / kFiles[i], fs::copy_options::overwrite_existing, ec);
    }
    if (fs::exists(from / "images", ec))
        fs::copy(from / "images", to / "images", fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
}

Result BackupService::backup() {
    s_.saveAll();
    error_code ec;
    fs::path dst = fs::path(s_.backupsDir()) / stamp();
    copyAll(s_.dataDir(), dst);
    if (!fs::exists(dst / "users.dat", ec))
        return Result::failure("Backup failed - could not write files.");
    s_.events().activity(s_.users().currentId(), "created backup " + dst.filename().string());
    return Result::success("Backup saved: " + dst.filename().string());
}

vector<string> BackupService::list() const {
    vector<string> out;
    error_code ec;
    if (!fs::exists(s_.backupsDir(), ec)) return out;

    fs::directory_iterator it(s_.backupsDir(), ec);
    fs::directory_iterator end;
    while (it != end) {
        if (it->is_directory())
            out.push_back(it->path().filename().string());
        ++it;
    }

    // Bubble sort (descending)
    for (int i = 0; i < (int)out.size(); i++) {
        for (int j = 0; j < (int)out.size() - 1 - i; j++) {
            if (out[j] < out[j + 1])
                swap(out[j], out[j + 1]);
        }
    }
    return out;
}

Result BackupService::restore(const string& name) {
    error_code ec;
    fs::path src = fs::path(s_.backupsDir()) / name;
    if (!fs::exists(src / "users.dat", ec))
        return Result::failure("That backup is missing or incomplete.");
    copyAll(src, s_.dataDir());
    s_.loadAll();
    s_.index().rebuildUsers(s_.accounts());
    s_.index().rebuildTags(s_.postRepo(), Time::now());
    s_.events().system("system", "restored backup " + name);
    return Result::success("Restored backup " + name);
}   