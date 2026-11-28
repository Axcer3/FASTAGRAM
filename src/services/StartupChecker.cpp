#include "services/StartupChecker.h"

#include <filesystem>

#include "core/DataFileError.h"
#include "services/SampleData.h"
#include "services/Services.h"

namespace fs = std::filesystem;

namespace {
template <class T>
void checkRepo(const std::string& name, Repository<T>& repo, std::vector<std::string>& report) {
    try {
        if (repo.load() == RepoStatus::Missing) report.push_back(name + ": not found, starting empty");
    } catch (const DataFileError& e) {
        std::error_code ec;
        fs::copy_file(repo.path(), repo.path() + ".corrupt", fs::copy_options::overwrite_existing, ec);
        report.push_back(std::string(e.what()) + " - kept the readable records, original saved as " + name + ".corrupt");
    }
}
}  // namespace

std::vector<std::string> StartupChecker::run() {
    std::vector<std::string> report;
    std::error_code ec;
    fs::create_directories(s_.dataDir(), ec);
    fs::create_directories(s_.imagesDir(), ec);
    fs::create_directories(s_.backupsDir(), ec);
    s_.config().load();

    checkRepo("users.dat", s_.accounts(), report);
    checkRepo("posts.dat", s_.postRepo(), report);
    checkRepo("comments.dat", s_.commentRepo(), report);
    checkRepo("messages.dat", s_.messageRepo(), report);
    checkRepo("follows.dat", s_.followRepo(), report);
    checkRepo("stories.dat", s_.storyRepo(), report);
    checkRepo("notifications.dat", s_.notificationRepo(), report);
    checkRepo("groups.dat", s_.groupRepo(), report);

    int repaired = repairReferences(report);
    if (repaired > 0) report.push_back("Repaired " + std::to_string(repaired) + " broken reference(s).");

    int missingImages = 0;
    for (const auto& p : s_.postRepo().items())
        for (const auto& img : p->images())
            if (!img.empty() && img.compare(0, 4, "gen:") != 0 && !fs::exists(img, ec)) ++missingImages;
    if (missingImages > 0) report.push_back(std::to_string(missingImages) + " picture file(s) are missing (placeholders are shown).");

    if (s_.accounts().size() == 0 && s_.config().getBool("sample.data", true)) {
        SampleData::seed(s_);
        report.push_back("Fresh install: sample accounts created (password for all: password1).");
    }
    s_.users().ensureBot();
    s_.users().ensureAdmin();
    s_.saveAll();
    if (report.empty()) report.push_back("All data files loaded correctly.");
    for (const auto& line : report) s_.events().system("startup", line);
    return report;
}

int StartupChecker::repairReferences(std::vector<std::string>&) {
    int fixed = 0;
    auto userExists = [&](int id) { return s_.accounts().find(id) != nullptr; };
    fixed += s_.postRepo().removeIf([&](const Post& p) { return !userExists(p.authorId()); });
    fixed += s_.commentRepo().removeIf([&](const Comment& c) {
        return !userExists(c.authorId()) || !s_.postRepo().find(c.postId());
    });
    fixed += s_.followRepo().removeIf([&](const Follow& f) { return !userExists(f.fromId()) || !userExists(f.toId()); });
    fixed += s_.storyRepo().removeIf([&](const Story& st) { return !userExists(st.authorId()); });
    fixed += s_.messageRepo().removeIf([&](const Message& m) { return !userExists(m.senderId()) || !userExists(m.receiverId()); });
    fixed += s_.notificationRepo().removeIf([&](const Notification& n) {
        return !userExists(n.recipientId()) || !userExists(n.actorId()) ||
               (n.postId() != 0 && !s_.postRepo().find(n.postId()));
    });
    return fixed;
}
