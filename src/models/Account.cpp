#include "models/Account.h"
#include <algorithm>
#include "core/PasswordHasher.h"
#include "core/TextUtil.h"
using namespace std;


Account::Account(const string& username, const string& displayName)
    : username_(username), displayName_(displayName), createdAt_(Time::now()) {
    // Simple hash: length * 7 + first char
    if (username.empty())
        avatarSeed_ = 0;
    else
        avatarSeed_ = (int)(username.size() * 7 + username[0]);
}

// --- Profile setters (return false if the value is invalid) ---

bool Account::setUsername(const string& name) {
    if (!TextUtil::isValidUsername(name)) return false;
    username_ = name;
    return true;
}

bool Account::setDisplayName(const string& name) {
    string t = TextUtil::trim(name);
    if (t.empty() || t.size() > 30) return false;
    displayName_ = t;
    return true;
}

bool Account::setBio(const string& bio) {
    if (bio.size() > 150) return false;
    bio_ = bio;
    return true;
}

// --- Password ---

// Hashes the password with a fresh random salt. Minimum 6 characters.
bool Account::setPassword(const string& plain) {
    if (plain.size() < 6) return false;
    salt_ = PasswordHasher::makeSalt();
    hash_ = PasswordHasher::hash(plain, salt_);
    return true;
}

// Re-hashes and compares. Returns false if no password is set yet.
bool Account::checkPassword(const string& plain) const {
    if (salt_.empty()) return false;
    return PasswordHasher::verify(plain, salt_, hash_);
}


void Account::recordPost(const Time& when) {
    long long day = when.dayNumber();

    if (day == lastPostDay_) return;

    streak_ = (day == lastPostDay_ + 1) ? streak_ + 1 : 1;
    lastPostDay_ = day;
}

int Account::currentStreak(const Time& now) const {
    return (now.dayNumber() - lastPostDay_ <= 1) ? streak_ : 0;
}


BadgeStats Account::badgeStats(int postCount, int followerCount, int likesReceived, const Time& now) const {
    BadgeStats s;
    s.posts = postCount;
    s.followers = followerCount;
    s.streakDays = currentStreak(now);
    s.likesReceived = likesReceived;
    return s;
}

// Returns the names of all badges the user has earned.
vector<string> Account::badges(int postCount, int followerCount, const Time& now, int likesReceived) const {
    return BadgeCatalog::earnedNames(badgeStats(postCount, followerCount, likesReceived, now));
}

// --- Saved posts (with collections) ---

// Save a post to a collection. If already saved, just update the collection.
void Account::savePost(int postId, const string& collection) {
    string col = collection.empty() ? "All saved" : collection;

    // If already saved, update its collection
    for (int i = 0; i < (int)savedIds_.size(); i++) {
        if (savedIds_[i] == postId) {
            savedCollections_[i] = col;
            return;
        }
    }

    savedIds_.push_back(postId);
    savedCollections_.push_back(col);
}

bool Account::unsavePost(int postId) {
    for (int i = 0; i < (int)savedIds_.size(); i++) {
        if (savedIds_[i] == postId) {
            savedIds_.erase(savedIds_.begin() + i);
            savedCollections_.erase(savedCollections_.begin() + i);
            return true;
        }
    }
    return false;
}

bool Account::isSaved(int postId) const {
    return find(savedIds_.begin(), savedIds_.end(), postId) != savedIds_.end();
}

vector<int> Account::savedPosts(const string& collection) const {
    vector<int> out;
    for (int i = 0; i < (int)savedIds_.size(); i++) {
        if (collection.empty() || savedCollections_[i] == collection)
            out.push_back(savedIds_[i]);
    }
    return out;
}

// List all unique collection names (in order of first appearance).
vector<string> Account::collections() const {
    vector<string> out;
    for (int i = 0; i < (int)savedCollections_.size(); i++) {
        string c = savedCollections_[i];
        if (find(out.begin(), out.end(), c) == out.end())
            out.push_back(c);
    }
    return out;
}


void Account::addRecentSearch(const string& query) {
    string q = TextUtil::trim(query);
    if (q.empty()) return;

    recent_.erase(remove(recent_.begin(), recent_.end(), q), recent_.end());

    recent_.insert(recent_.begin(), q);

    if (recent_.size() > 8) recent_.pop_back();
}


void Account::write(BinaryWriter& out) const {
    out.writeString(username_).writeString(displayName_).writeString(bio_);
    out.writeString(salt_).writeString(hash_);
    out.writeInt(avatarSeed_).writeBool(private_).writeTime(createdAt_);
    out.writeBool(dark_).writeBool(calm_).writeInt(reminderMinutes_);
    out.writeInt(streak_).writeInt64(lastPostDay_);
    out.writeInts(savedIds_).writeStrings(savedCollections_).writeStrings(recent_);
    writeExtra(out);
}

// Read all account data from a binary file.
void Account::read(BinaryReader& in) {
    username_ = in.readString();
    displayName_ = in.readString();
    bio_ = in.readString();
    salt_ = in.readString();
    hash_ = in.readString();
    avatarSeed_ = in.readInt();
    private_ = in.readBool();
    createdAt_ = in.readTime();
    dark_ = in.readBool();
    calm_ = in.readBool();
    reminderMinutes_ = in.readInt();
    streak_ = in.readInt();
    lastPostDay_ = in.readInt64();
    savedIds_ = in.readInts();
    savedCollections_ = in.readStrings();
    recent_ = in.readStrings();

    // Safety: if the two vectors got out of sync, reset collections to default
    if (savedCollections_.size() != savedIds_.size())
        savedCollections_.assign(savedIds_.size(), "All saved");

    readExtra(in);
}   