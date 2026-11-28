#pragma once
#include <string>
#include <vector>

#include "models/Account.h"
#include "models/Post.h"

class Services;

enum class SortMode { Newest, MostLiked, Oldest };

// Read-only queries that decide who may see what and in which order (F1-F4, Q1-Q4).
// Every visibility rule (blocks, private accounts, scheduled posts, sealed capsules)
// lives here so no screen has to repeat it.
class FeedService {
public:
    // Functors used with std::sort.
    struct NewestFirst {
        bool operator()(const Post* a, const Post* b) const {
            return a->createdAt() != b->createdAt() ? a->createdAt() > b->createdAt() : a->id() > b->id();
        }
    };
    struct OldestFirst {
        bool operator()(const Post* a, const Post* b) const { return NewestFirst()(b, a); }
    };
    struct MostLiked {
        bool operator()(const Post* a, const Post* b) const {
            return a->likeCount() != b->likeCount() ? a->likeCount() > b->likeCount() : NewestFirst()(a, b);
        }
    };

    explicit FeedService(Services& s) : s_(s) {}

    bool canViewProfile(const Account& owner, int viewerId) const;
    bool canView(const Post& post, int viewerId) const;     // may the viewer open this post?

    std::vector<Post*> home(int viewerId, SortMode mode) const;
    std::vector<Post*> explore(int viewerId) const;
    std::vector<Post*> search(const std::string& query, int viewerId) const;
    std::vector<Post*> byTag(const std::string& tag, int viewerId) const;
    std::vector<Post*> profile(int ownerId, int viewerId) const;  // pinned first
    std::vector<Post*> archived(int ownerId) const;
    std::vector<Post*> drafts(int ownerId) const;                 // drafts and scheduled posts
    std::vector<Post*> saved(int userId) const;
    std::vector<Post*> board(PostKind kind, int viewerId) const;  // notices, events, lost & found

    static void sortPosts(std::vector<Post*>& posts, SortMode mode);

private:
    bool listable(const Post& post, int viewerId, const Time& now) const;  // published, not archived, viewable
    Services& s_;
};
