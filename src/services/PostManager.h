#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/Result.h"
#include "core/Time.h"
#include "models/Comment.h"
#include "models/Post.h"

class Services;

// Everything that changes a post: publish, edit, delete (with undo), like, vote,
// save, archive, pin, drafts and scheduled posts.
class PostManager {
public:
    explicit PostManager(Services& s) : s_(s) {}

    Post* publish(std::unique_ptr<Post> post);   // saved as published, draft or scheduled
    Post* find(int id) const;

    Result edit(int postId, int userId, const std::string& caption);
    Result remove(int postId, int userId);       // keeps the post for a short "undo" window
    bool canUndo() const { return undoPost_ != nullptr; }
    Result undoDelete(int userId);
    void expireUndo();                           // makes a delete permanent when the window passed
    void commitPendingDelete();                  // removes the picture files of the undone post

    bool toggleLike(int postId, int userId);
    Result vote(int postId, int userId, int option);
    Result toggleGoing(int postId, int userId);
    Result toggleSave(int postId, int userId, const std::string& collection = "");
    Result setArchived(int postId, int userId, bool on);
    Result setPinned(int postId, int userId, bool on);   // at most three pinned posts
    Result claim(int postId, int userId);                // lost & found: Open -> Claimed (original poster only)
    Result publishDraft(int postId, int userId);
    Result report(int postId, int userId, const std::string& reason);

    void publishDue();                           // scheduled posts whose time has come
    int publishedCount(int authorId) const;
    int totalLikes(int authorId) const;
    void removeAllFor(int userId);               // used when an account is deleted
    void save();

private:
    void afterPublish(Post& post);               // streaks, mention notices, tag index
    void purge(int postId);                      // permanent removal with every dependent record

    Services& s_;
    std::unique_ptr<Post> undoPost_;
    std::vector<std::unique_ptr<Comment>> undoComments_;
    Time undoUntil_;
    int undoBy_ = 0;                     // who deleted it (an admin may delete someone else's post)
};
