#pragma once
#include <memory>
#include <string>
#include <vector>
using namespace std;

struct BadgeStats {
    int posts = 0;
    int followers = 0;
    int streakDays = 0;
    int likesReceived = 0;
};

class Badge {
public:
    virtual ~Badge() = default;
    virtual bool earned(const BadgeStats& stats) const = 0;
    virtual string name(const BadgeStats& stats) const = 0;
    virtual string description() const = 0;
    virtual unique_ptr<Badge> clone() const = 0;
};

class FirstPostBadge : public Badge {
public:
    bool earned(const BadgeStats& s) const override { return s.posts >= 1; }
    string name(const BadgeStats&) const override { return "First Post"; }
    string description() const override { return "Share your first post."; }
    unique_ptr<Badge> clone() const override { return make_unique<FirstPostBadge>(*this); }
};

class CampusVoiceBadge : public Badge {
public:
    bool earned(const BadgeStats& s) const override { return s.posts >= 10; }
    string name(const BadgeStats&) const override { return "Campus Voice"; }
    string description() const override { return "Share 10 posts."; }
    unique_ptr<Badge> clone() const override { return make_unique<CampusVoiceBadge>(*this); }
};

class PopularBadge : public Badge {
public:
    bool earned(const BadgeStats& s) const override { return s.followers >= 10; }
    string name(const BadgeStats&) const override { return "Popular"; }
    string description() const override { return "Reach 10 followers."; }
    unique_ptr<Badge> clone() const override { return make_unique<PopularBadge>(*this); }
};

class StreakBadge : public Badge {
public:
    explicit StreakBadge(int days = 3) : days_(days) {}
    bool earned(const BadgeStats& s) const override { return s.streakDays >= days_; }
    string name(const BadgeStats& s) const override { return to_string(s.streakDays) + "-day streak"; }
    string description() const override { return "Post on " + to_string(days_) + " days in a row."; }
    unique_ptr<Badge> clone() const override { return make_unique<StreakBadge>(*this); }
private:
    int days_;
};

class CrowdFavouriteBadge : public Badge {
public:
    bool earned(const BadgeStats& s) const override { return s.likesReceived >= 25; }
    string name(const BadgeStats&) const override { return "Crowd Favourite"; }
    string description() const override { return "Collect 25 likes on your posts."; }
    unique_ptr<Badge> clone() const override { return make_unique<CrowdFavouriteBadge>(*this); }
};

class BadgeCatalog {
public:
    static const vector<unique_ptr<Badge>>& all();
    static vector<string> earnedNames(const BadgeStats& stats);
};   