#pragma once
#include <string>
#include <vector>

#include "models/Account.h"
#include "models/Comment.h"
#include "models/Follow.h"
#include "models/Group.h"
#include "models/Message.h"
#include "models/Notification.h"
#include "models/Post.h"
#include "models/Story.h"
#include "core/EventBus.h"
#include "services/ActivityLog.h"
#include "services/BackupService.h"
#include "services/BotService.h"
#include "services/CommentManager.h"
#include "services/ConfigFile.h"
#include "services/ExportService.h"
#include "services/FeedService.h"
#include "services/FollowManager.h"
#include "services/Listeners.h"
#include "services/GroupManager.h"
#include "services/MessageManager.h"
#include "services/ModelFactory.h"
#include "services/NotificationManager.h"
#include "services/PostManager.h"
#include "services/ReportLog.h"
#include "services/Repository.h"
#include "services/StartupChecker.h"
#include "services/StoryManager.h"
#include "services/TextIndex.h"
#include "services/UsageTracker.h"
#include "services/UserManager.h"

// Facade that owns every repository, log and manager (composition). The managers
// hold a reference back to it so they can cooperate, which is how deleting a post
// can also clean up its comments, notifications and saved entries.
class Services {
public:
    explicit Services(const std::string& dataDir);
    ~Services();

    // --- repositories ----------------------------------------------------------
    Repository<Account>& accounts() { return accounts_; }
    Repository<Post>& postRepo() { return postRepo_; }
    Repository<Comment>& commentRepo() { return commentRepo_; }
    Repository<Message>& messageRepo() { return messageRepo_; }
    Repository<Follow>& followRepo() { return followRepo_; }
    Repository<Story>& storyRepo() { return storyRepo_; }
    Repository<Notification>& notificationRepo() { return notificationRepo_; }
    Repository<Group>& groupRepo() { return groupRepo_; }

    // --- text files ------------------------------------------------------------
    ConfigFile& config() { return config_; }
    ActivityLog& activity() { return activity_; }
    EventBus& events() { return bus_; }
    EventCounter& eventCounter() { return counter_; }
    ReportLog& reports() { return reports_; }
    TextIndex& index() { return index_; }

    // --- managers --------------------------------------------------------------
    UserManager& users() { return users_; }
    PostManager& posts() { return posts_; }
    CommentManager& comments() { return comments_; }
    FollowManager& follows() { return follows_; }
    StoryManager& stories() { return stories_; }
    MessageManager& messages() { return messages_; }
    NotificationManager& notifications() { return notifications_; }
    GroupManager& groups() { return groups_; }
    FeedService& feed() { return feed_; }
    BackupService& backup() { return backup_; }
    ExportService& exporter() { return exporter_; }
    StartupChecker& startup() { return startup_; }
    BotService& bot() { return bot_; }
    UsageTracker& usage() { return usage_; }

    // --- files and housekeeping --------------------------------------------------
    const std::string& dataDir() const { return dataDir_; }
    std::string path(const std::string& file) const { return dataDir_ + "/" + file; }
    std::string imagesDir() const { return dataDir_ + "/images"; }
    std::string backupsDir() const { return dataDir_ + "/backups"; }

    void loadAll();   // reloads every binary file (used after a restore)
    void saveAll();
    void tick();      // call every few seconds: scheduled posts, story expiry, undo expiry

    // Copies a picture the person chose into the images folder; returns its new path or "".
    std::string importImage(const std::string& sourcePath);
    // Deletes copied pictures that no remaining post or story uses.
    void removeUnusedImages(const std::vector<std::string>& paths);

private:
    std::string dataDir_;
    Repository<Account> accounts_;
    Repository<Post> postRepo_;
    Repository<Comment> commentRepo_;
    Repository<Message> messageRepo_;
    Repository<Follow> followRepo_;
    Repository<Story> storyRepo_;
    Repository<Notification> notificationRepo_;
    Repository<Group> groupRepo_;
    ConfigFile config_;
    ActivityLog activity_;
    ReportLog reports_;
    TextLog moderation_;
    EventBus bus_;                       // before the managers: they publish to it
    ActivityLogListener activityListener_;
    ModerationLogListener moderationListener_;
    EventCounter counter_;
    TextIndex index_;
    UserManager users_;
    PostManager posts_;
    CommentManager comments_;
    FollowManager follows_;
    StoryManager stories_;
    MessageManager messages_;
    NotificationManager notifications_;
    GroupManager groups_;
    FeedService feed_;
    BackupService backup_;
    ExportService exporter_;
    StartupChecker startup_;
    BotService bot_;
    UsageTracker usage_;
    int importCounter_ = 0;
};
