#include "models/Account.h"

#include <algorithm>

#include "core/PasswordHasher.h"
#include "core/TextUtil.h"

Account::Account(const std::string& username, const std::string& displayName)
    : username_(username), displayName_(displayName), createdAt_(Time::now()) {
    avatarSeed_ = static_cast<int>(username.size() * 7 + (username.empty() ? 0 : username[0]));
}

bool Account::setUsername(const std::string& name) {
    if (!TextUtil::isValidUsername(name)) return false;
    username_ = name;
    return true;
}

bool Account::setDisplayName(const std::string& name) {
    std::string t = TextUtil::trim(name);
    if (t.empty() || t.size() > 30) return false;
    displayName_ = t;
    return true;
}

bool Account::setBio(const std::string& bio) {
    if (bio.size() > 150) return false;
    bio_ = bio;
    return true;
}

bool Account::setPassword(const std::string& plain) {
    if (plain.size() < 6) return false;
    salt_ = PasswordHasher::makeSalt();
    hash_ = PasswordHasher::hash(plain, salt_);
    return true;
}

bool Account::checkPassword(const std::string& plain) const {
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

std::vector<std::string> Account::badges(int postCount, int followerCount, const Time& now, int likesReceived) const {
    return BadgeCatalog::earnedNames(badgeStats(postCount, followerCount, likesReceived, now));
}

void Account::savePost(int postId, const std::string& collection) {
    std::string col = collection.empty() ? "All saved" : collection;
    for (std::size_t i = 0; i < savedIds_.size(); ++i)
        if (savedIds_[i] == postId) {
            savedCollections_[i] = col;
            return;
        }
    savedIds_.push_back(postId);
    savedCollections_.push_back(col);
}

bool Account::unsavePost(int postId) {
    for (std::size_t i = 0; i < savedIds_.size(); ++i)
        if (savedIds_[i] == postId) {
            savedIds_.erase(savedIds_.begin() + static_cast<long>(i));
            savedCollections_.erase(savedCollections_.begin() + static_cast<long>(i));
            return true;
        }
    return false;
}

bool Account::isSaved(int postId) const {
    return std::find(savedIds_.begin(), savedIds_.end(), postId) != savedIds_.end();
}

std::vector<int> Account::savedPosts(const std::string& collection) const {
    std::vector<int> out;
    for (std::size_t i = 0; i < savedIds_.size(); ++i)
        if (collection.empty() || savedCollections_[i] == collection) out.push_back(savedIds_[i]);
    return out;
}

std::vector<std::string> Account::collections() const {
    std::vector<std::string> out;
    for (const auto& c : savedCollections_)
        if (std::find(out.begin(), out.end(), c) == out.end()) out.push_back(c);
    return out;
}

void Account::addRecentSearch(const std::string& query) {
    std::string q = TextUtil::trim(query);
    if (q.empty()) return;
    recent_.erase(std::remove(recent_.begin(), recent_.end(), q), recent_.end());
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
    if (savedCollections_.size() != savedIds_.size()) savedCollections_.assign(savedIds_.size(), "All saved");
    readExtra(in);
}
