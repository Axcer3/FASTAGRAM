#include "services/ExportService.h"
#include <fstream>
#include <map>
#include "services/Services.h"
using namespace std;

Result ExportService::exportSummary(int userId) {
    Account* a = s_.users().byId(userId);
    if (!a) return Result::failure("Account not found.");

    string path = s_.path("export_" + a->username() + ".txt");
    ofstream f(path, ios::trunc);
    if (!f) return Result::failure("Could not write " + path);

    Time now = Time::now();
    f << "FASTagram summary for @" << a->username() << "\n";
    f << "Generated: " << now.format() << "\n\n";
    f << "Name:      " << a->displayName() << "\n";
    f << "Type:      " << a->typeName() << " (" << a->subtitle() << ")\n";
    f << "Joined:    " << a->createdAt().format() << "\n";
    f << "Private:   " << (a->isPrivate() ? "yes" : "no") << "\n";
    f << "Bio:       " << a->bio() << "\n\n";

    int posts = s_.posts().publishedCount(userId);
    int followers = s_.follows().followerCount(userId);
    f << "Posts:     " << posts << "\n";
    f << "Followers: " << followers << "\n";
    f << "Following: " << s_.follows().followingCount(userId) << "\n";
    f << "Likes received: " << s_.posts().totalLikes(userId) << "\n";
    f << "Streak:    " << a->currentStreak(now) << " day(s)\n";
    f << "Badges:    ";
    vector<string> badges = a->badges(posts, followers, now);
    for (int i = 0; i < (int)badges.size(); i++) f << badges[i] << "; ";
    f << "\n\n";

    map<string, int> tags;
    f << "Your posts:\n";
    vector<Post*> profilePosts = s_.feed().profile(userId, userId);
    for (int i = 0; i < (int)profilePosts.size(); i++) {
        Post* p = profilePosts[i];
        f << "  #" << p->id() << " [" << p->kindName() << "] " << p->createdAt().format() << " - "
          << p->likeCount() << " likes, " << s_.comments().countFor(p->id()) << " comments - " << p->preview() << "\n";
        vector<string> hs = p->hashtags();
        for (int j = 0; j < (int)hs.size(); j++) tags[hs[j]]++;
    }

    f << "\nHashtags you use:\n";
    for (map<string, int>::iterator it = tags.begin(); it != tags.end(); ++it)
        f << "  #" << it->first << " x" << it->second << "\n";

    f << "\nFollowers:\n";
    vector<int> fol = s_.follows().followers(userId);
    for (int i = 0; i < (int)fol.size(); i++)
        f << "  " << s_.users().handleOf(fol[i]) << "\n";

    f << "\nFollowing:\n";
    vector<int> fwl = s_.follows().following(userId);
    for (int i = 0; i < (int)fwl.size(); i++)
        f << "  " << s_.users().handleOf(fwl[i]) << "\n";

    s_.events().activity(userId, "exported account summary");
    return Result::success(path);
}   