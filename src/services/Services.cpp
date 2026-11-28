#include "services/Services.h"

#include <algorithm>
#include <filesystem>

#include "core/TextUtil.h"

namespace fs = std::filesystem;

Services::Services(const std::string& dataDir)
    : dataDir_(dataDir),
      accounts_(dataDir + "/users.dat", &ModelFactory::makeAccount),
      postRepo_(dataDir + "/posts.dat", &ModelFactory::makePost),
      commentRepo_(dataDir + "/comments.dat", &ModelFactory::makeComment),
      messageRepo_(dataDir + "/messages.dat", &ModelFactory::makeMessage),
      followRepo_(dataDir + "/follows.dat", &ModelFactory::makeFollow),
      storyRepo_(dataDir + "/stories.dat", &ModelFactory::makeStory),
      notificationRepo_(dataDir + "/notifications.dat", &ModelFactory::makeNotification),
      groupRepo_(dataDir + "/groups.dat", &ModelFactory::makeGroup),
      config_(dataDir + "/config.txt"),
      activity_(dataDir + "/activity.log"),
      reports_(dataDir + "/reports.txt"),
      moderation_(dataDir + "/moderation.log"),
      activityListener_(activity_),
      moderationListener_(moderation_),
      index_(dataDir + "/users_index.txt", dataDir + "/tags.txt"),
      users_(*this),
      posts_(*this),
      comments_(*this),
      follows_(*this),
      stories_(*this),
      messages_(*this),
      notifications_(*this),
      groups_(*this),
      feed_(*this),
      backup_(*this),
      exporter_(*this),
      startup_(*this) {
    bus_.subscribe(&activityListener_);
    bus_.subscribe(&moderationListener_);
    bus_.subscribe(&counter_);
}

Services::~Services() {
    bus_.unsubscribe(&activityListener_);
    bus_.unsubscribe(&moderationListener_);
    bus_.unsubscribe(&counter_);
}

void Services::loadAll() {
    posts_.commitPendingDelete();
    accounts_.load();
    postRepo_.load();
    commentRepo_.load();
    messageRepo_.load();
    followRepo_.load();
    storyRepo_.load();
    notificationRepo_.load();
    groupRepo_.load();
    config_.load();
}

void Services::saveAll() {
    accounts_.save();
    postRepo_.save();
    commentRepo_.save();
    messageRepo_.save();
    followRepo_.save();
    storyRepo_.save();
    notificationRepo_.save();
    groupRepo_.save();
    config_.save();
    index_.rebuildUsers(accounts_);
    index_.rebuildTags(postRepo_, Time::now());
}

void Services::tick() {
    posts_.publishDue();
    posts_.expireUndo();
    stories_.purgeExpired();
}

std::string Services::importImage(const std::string& sourcePath) {
    std::error_code ec;
    fs::path src(sourcePath);
    std::string ext = TextUtil::lower(src.extension().string());
    if (ext != ".png" && ext != ".jpg" && ext != ".jpeg" && ext != ".bmp") return "";
    if (!fs::exists(src, ec)) return "";
    fs::create_directories(imagesDir(), ec);
    std::string name = "img_" + std::to_string(Time::now().seconds()) + "_" + std::to_string(++importCounter_) + ext;
    fs::path dst = fs::path(imagesDir()) / name;
    fs::copy_file(src, dst, fs::copy_options::overwrite_existing, ec);
    return ec ? "" : dst.generic_string();
}

void Services::removeUnusedImages(const std::vector<std::string>& paths) {
    std::string prefix = imagesDir() + "/";
    for (const auto& path : paths) {
        if (!TextUtil::startsWith(path, prefix)) continue;  // generated pictures or user's own files
        bool used = false;
        for (const auto& p : postRepo_.items()) {
            auto imgs = p->images();
            if (std::find(imgs.begin(), imgs.end(), path) != imgs.end()) used = true;
        }
        for (const auto& s : storyRepo_.items())
            if (s->image() == path) used = true;
        if (!used) {
            std::error_code ec;
            fs::remove(path, ec);
        }
    }
}
