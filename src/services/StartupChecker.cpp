#include "services/StartupChecker.h"
#include <filesystem>
#include "core/DataFileError.h"
#include "services/SampleData.h"
#include "services/Services.h"
using namespace std;
namespace fs = filesystem;

template <class T>
void checkRepo(const string &name, Repository<T> &repo, vector<string> &report)
{
    try
    {
        if (repo.load() == RepoStatus::Missing)
            report.push_back(name + ": not found, starting empty");
    }
    catch (const DataFileError &e)
    {
        error_code ec;
        fs::copy_file(repo.path(), repo.path() + ".corrupt", fs::copy_options::overwrite_existing, ec);
        report.push_back(string(e.what()) + " - kept the readable records, original saved as " + name + ".corrupt");
    }
}

vector<string> StartupChecker::run()
{
    vector<string> report;
    error_code ec;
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
    if (repaired > 0)
        report.push_back("Repaired " + to_string(repaired) + " broken reference(s).");

    int missingImages = 0;
    auto &posts = s_.postRepo().items();
    for (int i = 0; i < (int)posts.size(); i++)
    {
        vector<string> imgs = posts[i]->images();
        for (int j = 0; j < (int)imgs.size(); j++)
        {
            if (!imgs[j].empty() && imgs[j].compare(0, 4, "gen:") != 0 && !fs::exists(imgs[j], ec))
                ++missingImages;
        }
    }
    if (missingImages > 0)
        report.push_back(to_string(missingImages) + " picture file(s) are missing (placeholders are shown).");

    if (s_.accounts().size() == 0 && s_.config().getBool("sample.data", true))
    {
        SampleData::seed(s_);
        report.push_back("Fresh install: sample accounts created (password for all: password1).");
    }

    s_.users().ensureBot();
    s_.users().ensureAdmin();
    s_.saveAll();

    if (report.empty())
        report.push_back("All data files loaded correctly.");

    for (int i = 0; i < (int)report.size(); i++)
        s_.events().system("startup", report[i]);

    return report;
}

int StartupChecker::repairReferences(vector<string> &)
{
    int fixed = 0;

    fixed += s_.postRepo().removeIf([&](const Post &p)
                                    { return s_.accounts().find(p.authorId()) == nullptr; });
    fixed += s_.commentRepo().removeIf([&](const Comment &c)
                                       { return s_.accounts().find(c.authorId()) == nullptr || s_.postRepo().find(c.postId()) == nullptr; });
    fixed += s_.followRepo().removeIf([&](const Follow &f)
                                      { return s_.accounts().find(f.fromId()) == nullptr || s_.accounts().find(f.toId()) == nullptr; });
    fixed += s_.storyRepo().removeIf([&](const Story &st)
                                     { return s_.accounts().find(st.authorId()) == nullptr; });
    fixed += s_.messageRepo().removeIf([&](const Message &m)
                                       { return s_.accounts().find(m.senderId()) == nullptr || s_.accounts().find(m.receiverId()) == nullptr; });
    fixed += s_.notificationRepo().removeIf([&](const Notification &n)
                                            { return s_.accounts().find(n.recipientId()) == nullptr ||
                                                     s_.accounts().find(n.actorId()) == nullptr ||
                                                     (n.postId() != 0 && s_.postRepo().find(n.postId()) == nullptr); });
    return fixed;
}