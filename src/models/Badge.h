#pragma once
#include <memory>
#include <string>
#include <vector>

// What a badge needs to know to decide whether it has been earned.
struct BadgeStats {
    int posts = 0;
    int followers = 0;
    int streakDays = 0;
    int likesReceived = 0;
};

// Abstract achievement. Each derived badge owns its own "earned" rule, so adding a
// new achievement means adding a class, never editing a chain of if-statements.
class Badge {
public:
    virtual ~Badge() = default;
    virtual bool earned(const BadgeStats& stats) const = 0;
    virtual std::string name(const BadgeStats& stats) const = 0;   // may mention a count ("5-day streak")
    virtual std::string description() const = 0;                   // how to earn it
    virtual std::unique_ptr<Badge> clone() const = 0;
};

class FirstPostBadge : public Badge {
public:
    bool earned(const BadgeStats& s) const override { return s.posts >= 1; }
    std::string name(const BadgeStats&) const override { return "First Post"; }
    std::string description() const override { return "Share your first post."; }
    std::unique_ptr<Badge> clone() const override { return std::make_unique<FirstPostBadge>(*this); }
};

class CampusVoiceBadge : public Badge {
public:
    bool earned(const BadgeStats& s) const override { return s.posts >= 10; }
    std::string name(const BadgeStats&) const override { return "Campus Voice"; }
    std::string description() const override { return "Share 10 posts."; }
    std::unique_ptr<Badge> clone() const override { return std::make_unique<CampusVoiceBadge>(*this); }
};

class PopularBadge : public Badge {
public:
    bool earned(const BadgeStats& s) const override { return s.followers >= 10; }
    std::string name(const BadgeStats&) const override { return "Popular"; }
    std::string description() const override { return "Reach 10 followers."; }
    std::unique_ptr<Badge> clone() const override { return std::make_unique<PopularBadge>(*this); }
};

class StreakBadge : public Badge {
public:
    explicit StreakBadge(int days = 3) : days_(days) {}
    bool earned(const BadgeStats& s) const override { return s.streakDays >= days_; }
    std::string name(const BadgeStats& s) const override { return std::to_string(s.streakDays) + "-day streak"; }
    std::string description() const override { return "Post on " + std::to_string(days_) + " days in a row."; }
    std::unique_ptr<Badge> clone() const override { return std::make_unique<StreakBadge>(*this); }
private:
    int days_;
};

class CrowdFavouriteBadge : public Badge {
public:
    bool earned(const BadgeStats& s) const override { return s.likesReceived >= 25; }
    std::string name(const BadgeStats&) const override { return "Crowd Favourite"; }
    std::string description() const override { return "Collect 25 likes on your posts."; }
    std::unique_ptr<Badge> clone() const override { return std::make_unique<CrowdFavouriteBadge>(*this); }
};

// The list of every badge the app knows about, held polymorphically.
class BadgeCatalog {
public:
    static const std::vector<std::unique_ptr<Badge>>& all();
    static std::vector<std::string> earnedNames(const BadgeStats& stats);
};
