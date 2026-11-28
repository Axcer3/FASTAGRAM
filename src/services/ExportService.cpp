#include "services/ExportService.h"

#include <fstream>
#include <map>

#include "services/Services.h"

Result ExportService::exportSummary(int userId) {
    Account* a = s_.users().byId(userId);
    if (!a) return Result::failure("Account not found.");
    std::string path = s_.path("export_" + a->username() + ".txt");
    std::ofstream f(path, std::ios::trunc);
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
    for (const auto& b : a->badges(posts, followers, now)) f << b << "; ";
    f << "\n\n";

    std::map<std::string, int> tags;
    f << "Your posts:\n";
    for (Post* p : s_.feed().profile(userId, userId)) {
        f << "  #" << p->id() << " [" << p->kindName() << "] " << p->createdAt().format() << " - "
          << p->likeCount() << " likes, " << s_.comments().countFor(p->id()) << " comments - " << p->preview() << "\n";
        for (const auto& t : p->hashtags()) ++tags[t];
    }
    f << "\nHashtags you use:\n";
    for (const auto& kv : tags) f << "  #" << kv.first << " x" << kv.second << "\n";
    f << "\nFollowers:\n";
    for (int id : s_.follows().followers(userId)) f << "  " << s_.users().handleOf(id) << "\n";
    f << "\nFollowing:\n";
    for (int id : s_.follows().following(userId)) f << "  " << s_.users().handleOf(id) << "\n";
    s_.events().activity(userId, "exported account summary");
    return Result::success(path);
}
