#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/Time.h"
#include "models/Badge.h"
#include "models/Entity.h"

// Abstract account. Student, Faculty, Society and Bot accounts differ in
// permissions and in the extra data they carry; everything shared lives here.
// All fields are private: callers go through validating setters, so an
// Account can never be left in an invalid state.
class Account : public Entity {
public:
    Account() = default;
    Account(const std::string& username, const std::string& displayName);

    // --- polymorphic behaviour -------------------------------------------------
    virtual std::string typeName() const = 0;
    virtual std::string subtitle() const { return ""; }      // roll number, department, ...
    virtual bool canPostNotices() const { return false; }
    virtual bool canCreateEvents() const { return false; }
    virtual bool isBot() const { return false; }
    virtual bool isAdmin() const { return false; }
    // Who may change what: asked of the account, so each account type answers for itself.
    virtual bool canEditPost(int postAuthorId) const { return postAuthorId == id(); }
    virtual bool canDeletePost(int postAuthorId) const { return postAuthorId == id(); }
    virtual bool canDeleteComment(int commentAuthorId, int postAuthorId) const {
        return commentAuthorId == id() || postAuthorId == id();
    }
    virtual std::unique_ptr<Account> clone() const = 0;      // deep copy

    // --- profile (validated) ---------------------------------------------------
    const std::string& username() const { return username_; }
    const std::string& displayName() const { return displayName_; }
    const std::string& bio() const { return bio_; }
    int avatarSeed() const { return avatarSeed_; }
    bool isPrivate() const { return private_; }
    const Time& createdAt() const { return createdAt_; }

    bool setUsername(const std::string& name);       // 3-20 chars: a-z 0-9 _ .
    bool setDisplayName(const std::string& name);    // 1-30 chars
    bool setBio(const std::string& bio);             // up to 150 chars
    Account& setAvatarSeed(int seed) { avatarSeed_ = seed; return *this; }
    Account& setPrivate(bool p) { private_ = p; return *this; }

    // --- credentials -----------------------------------------------------------
    bool setPassword(const std::string& plain);      // false when shorter than 6 chars
    bool checkPassword(const std::string& plain) const;

    // --- preferences -----------------------------------------------------------
    bool darkTheme() const { return dark_; }
    bool calmMode() const { return calm_; }
    int reminderMinutes() const { return reminderMinutes_; }  // 0 = off
    Account& setDarkTheme(bool v) { dark_ = v; return *this; }
    Account& setCalmMode(bool v) { calm_ = v; return *this; }
    Account& setReminderMinutes(int m) { reminderMinutes_ = m < 0 ? 0 : m; return *this; }

    // --- streaks and badges ----------------------------------------------------
    void recordPost(const Time& when);
    int currentStreak(const Time& now) const;
    BadgeStats badgeStats(int postCount, int followerCount, int likesReceived, const Time& now) const;
    std::vector<std::string> badges(int postCount, int followerCount, const Time& now, int likesReceived = 0) const;

    // --- saved posts (collections) --------------------------------------------
    void savePost(int postId, const std::string& collection);
    bool unsavePost(int postId);
    bool isSaved(int postId) const;
    std::vector<int> savedPosts(const std::string& collection = "") const;  // "" = all
    std::vector<std::string> collections() const;

    // --- recent searches -------------------------------------------------------
    void addRecentSearch(const std::string& query);
    void clearRecentSearches() { recent_.clear(); }
    const std::vector<std::string>& recentSearches() const { return recent_; }

    // --- storage ---------------------------------------------------------------
    void write(BinaryWriter& out) const final;
    void read(BinaryReader& in) final;

protected:
    virtual void writeExtra(BinaryWriter&) const {}
    virtual void readExtra(BinaryReader&) {}

private:
    std::string username_;
    std::string displayName_;
    std::string bio_;
    std::string salt_;
    std::string hash_;
    int avatarSeed_ = 0;
    bool private_ = false;
    Time createdAt_;
    bool dark_ = false;
    bool calm_ = false;
    int reminderMinutes_ = 0;
    int streak_ = 0;
    long long lastPostDay_ = -10;
    std::vector<int> savedIds_;
    std::vector<std::string> savedCollections_;
    std::vector<std::string> recent_;
};
