#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/Result.h"
#include "models/Comment.h"

class Services;

// A comment together with the replies it holds (composition): replies are nodes too, so a
// thread can nest to any depth. Built on demand from the flat comment records.
struct CommentNode {
    Comment* comment = nullptr;
    int depth = 0;                       // 0 = top-level comment
    std::vector<CommentNode> replies;    // direct replies, oldest first
    int totalReplies() const {           // replies at every level below this one
        int n = 0;
        for (const auto& r : replies) n += 1 + r.totalReplies();
        return n;
    }
};

// Comments, replies and comment likes (I2, I3).
class CommentManager {
public:
    explicit CommentManager(Services& s) : s_(s) {}

    Result add(int postId, int authorId, int parentId, const std::string& text);
    Result remove(int commentId, int userId);   // the comment's author or the post's author
    bool toggleLike(int commentId, int userId);

    // The comment tree of a post: top-level comments oldest first, each holding its replies.
    // Hides comments from blocked people and from people the post's owner restricted
    // (together with everything below them).
    std::vector<CommentNode> thread(int postId, int viewerId) const;
    // Flat, depth-first list of the same tree (a comment followed by all of its replies).
    std::vector<Comment*> forPost(int postId, int viewerId) const;
    int depthOf(int commentId) const;                 // 0 for a top-level comment
    int countFor(int postId) const;

    void removeForPost(int postId);
    std::vector<std::unique_ptr<Comment>> extractForPost(int postId);  // for "undo delete"
    void restore(std::vector<std::unique_ptr<Comment>>&& comments);
    void removeAllFor(int userId);              // the user's comments plus their likes
    void save();

private:
    std::vector<int> descendantsOf(int commentId) const;   // every reply below a comment, at any depth
    Services& s_;
};
