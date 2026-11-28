#include "services/BackupService.h"

#include <algorithm>
#include <ctime>
#include <filesystem>

#include "services/Services.h"

namespace fs = std::filesystem;

namespace {
const char* kFiles[] = {"users.dat",         "posts.dat",   "comments.dat", "messages.dat",
                        "follows.dat",       "stories.dat", "notifications.dat", "groups.dat",
                        "config.txt",        "users_index.txt", "tags.txt", "activity.log", "reports.txt"};

std::string stamp() {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[32];
    std::strftime(buf, sizeof buf, "%Y%m%d-%H%M%S", &tm);
    return buf;
}

void copyAll(const fs::path& from, const fs::path& to) {
    std::error_code ec;
    fs::create_directories(to, ec);
    for (const char* f : kFiles)
        if (fs::exists(from / f, ec)) fs::copy_file(from / f, to / f, fs::copy_options::overwrite_existing, ec);
    if (fs::exists(from / "images", ec))
        fs::copy(from / "images", to / "images", fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
}
}  // namespace

Result BackupService::backup() {
    s_.saveAll();
    std::error_code ec;
    fs::path dst = fs::path(s_.backupsDir()) / stamp();
    copyAll(s_.dataDir(), dst);
    if (!fs::exists(dst / "users.dat", ec)) return Result::failure("Backup failed - could not write files.");
    s_.events().activity(s_.users().currentId(), "created backup " + dst.filename().string());
    return Result::success("Backup saved: " + dst.filename().string());
}

std::vector<std::string> BackupService::list() const {
    std::vector<std::string> out;
    std::error_code ec;
    if (!fs::exists(s_.backupsDir(), ec)) return out;
    for (const auto& e : fs::directory_iterator(s_.backupsDir(), ec))
        if (e.is_directory()) out.push_back(e.path().filename().string());
    std::sort(out.begin(), out.end(), std::greater<std::string>());
    return out;
}

Result BackupService::restore(const std::string& name) {
    std::error_code ec;
    fs::path src = fs::path(s_.backupsDir()) / name;
    if (!fs::exists(src / "users.dat", ec)) return Result::failure("That backup is missing or incomplete.");
    copyAll(src, s_.dataDir());
    s_.loadAll();
    s_.index().rebuildUsers(s_.accounts());
    s_.index().rebuildTags(s_.postRepo(), Time::now());
    s_.events().system("system", "restored backup " + name);
    return Result::success("Restored backup " + name);
}
