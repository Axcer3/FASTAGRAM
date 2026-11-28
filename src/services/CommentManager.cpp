#include "services/CommentManager.h"

#include <algorithm>
#include <functional>

#include "core/TextUtil.h"
#include "models/CommentNotification.h"
#include "services/Services.h"

void CommentManager::save() { s_.commentRepo().save(); }

Result CommentManager::add(int postId, int authorId, int parentId, const std::string& text) {
    Post* post = s_.posts().find(postId);
    if (!post || !s_.feed().canView(*post, authorId)) return Result::failure("This post is not available.");
    if (s_.follows().blockedEither(authorId, post->authorId())) return Result::failure("You cannot comment here.");
    std::string t = TextUtil::trim(text);
    if (t.empty()) return Result::failure("Write something first.");
    if (t.size() > Comment::kMaxLength) return Result::failure("Comments are limited to 300 characters.");

    int realParent = 0;
    int parentAuthor = 0;
    if (parentId != 0) {
        Comment* parent = s_.commentRepo().find(parentId);
        if (!parent || parent->postId() != postId) return Result::failure("The comment you replied to is gone.");
        realParent = parent->id();  // a reply can answer any comment, so threads nest at every level
        parentAuthor = parent->authorId();
    }
    s_.commentRepo().add(std::make_unique<Comment>(postId, authorId, realParent, t));
    s_.notifications().push(std::make_unique<CommentNotification>(post->authorId(), authorId, postId, t, false));
    if (parentAuthor != 0 && parentAuthor != post->authorId())
        s_.notifications().push(std::make_unique<CommentNotification>(parentAuthor, authorId, postId, t, true));
    s_.events().activity(authorId, "commented on post #" + std::to_string(postId));
    save();
    return Result::success("Comment added.");
}

Result CommentManager::remove(int commentId, int userId) {
    Comment* c = s_.commentRepo().find(commentId);
    if (!c) return Result::failure("Comment not found.");
    Post* post = s_.posts().find(c->postId());
    Account* me = s_.users().byId(userId);
    bool allowed = me && me->canDeleteComment(c->authorId(), post ? post->authorId() : 0);
    if (!allowed) return Result::failure("You can only delete your own comments.");
    int id = c->id();
    int author = c->authorId();
    // A comment owns its replies at every level, so the whole subtree goes with it.
    std::vector<int> doomed = descendantsOf(id);
    doomed.push_back(id);
    s_.commentRepo().removeIf([&](const Comment& x) { return std::find(doomed.begin(), doomed.end(), x.id()) != doomed.end(); });
    if (author != userId)
        s_.events().publish(Event::moderation(userId, "removed a comment by " + s_.users().handleOf(author), id));
    s_.events().activity(userId, "deleted a comment");
    save();
    return Result::success("Comment deleted.");
}

bool CommentManager::toggleLike(int commentId, int userId) {
    Comment* c = s_.commentRepo().find(commentId);
    if (!c) return false;
    bool liked = c->toggleLike(userId);
    save();
    return liked;
}

std::vector<int> CommentManager::descendantsOf(int commentId) const {
    std::vector<int> out;
    std::vector<int> frontier{commentId};
    while (!frontier.empty()) {
        int cur = frontier.back();
        frontier.pop_back();
        for (const auto& c : s_.commentRepo().items())
            if (c->parentId() == cur && std::find(out.begin(), out.end(), c->id()) == out.end()) {
                out.push_back(c->id());
                frontier.push_back(c->id());
            }
    }
    return out;
}

int CommentManager::depthOf(int commentId) const {
    int depth = 0;
    Comment* c = s_.commentRepo().find(commentId);
    while (c && c->parentId() != 0 && depth < 1000) {   // the limit guards against a corrupt parent loop
        c = s_.commentRepo().find(c->parentId());
        ++depth;
    }
    return depth;
}

std::vector<CommentNode> CommentManager::thread(int postId, int viewerId) const {
    Post* post = s_.posts().find(postId);
    int owner = post ? post->authorId() : 0;
    auto hidden = [&](const Comment& c) {
        if (c.authorId() == viewerId) return false;
        if (s_.follows().blockedEither(viewerId, c.authorId())) return true;
        return viewerId != owner && s_.follows().isRestricted(owner, c.authorId());
    };
    std::vector<Comment*> all;
    for (const auto& c : s_.commentRepo().items())
        if (c->postId() == postId && !hidden(*c)) all.push_back(c.get());
    auto byTime = [](const Comment* a, const Comment* b) {
        return a->createdAt() != b->createdAt() ? a->createdAt() < b->createdAt() : a->id() < b->id();
    };
    std::sort(all.begin(), all.end(), byTime);

    // Each comment becomes a node that holds the nodes of its replies. A comment whose parent is
    // hidden or gone is not shown, because it can only be reached through its parent.
    std::vector<int> visiting;
    std::function<CommentNode(Comment*, int)> build = [&](Comment* c, int depth) {
        CommentNode node;
        node.comment = c;
        node.depth = depth;
        visiting.push_back(c->id());
        for (Comment* r : all)
            if (r->parentId() == c->id() && std::find(visiting.begin(), visiting.end(), r->id()) == visiting.end())
                node.replies.push_back(build(r, depth + 1));
        visiting.pop_back();
        return node;
    };
    std::vector<CommentNode> roots;
    for (Comment* c : all)
        if (!c->isReply()) roots.push_back(build(c, 0));
    return roots;
}

std::vector<Comment*> CommentManager::forPost(int postId, int viewerId) const {
    std::vector<Comment*> out;
    std::function<void(const CommentNode&)> walk = [&](const CommentNode& n) {
        out.push_back(n.comment);
        for (const auto& r : n.replies) walk(r);
    };
    for (const auto& root : thread(postId, viewerId)) walk(root);
    return out;
}

int CommentManager::countFor(int postId) const {
    int n = 0;
    for (const auto& c : s_.commentRepo().items())
        if (c->postId() == postId) ++n;
    return n;
}

void CommentManager::removeForPost(int postId) {
    s_.commentRepo().removeIf([&](const Comment& c) { return c.postId() == postId; });
    save();
}

std::vector<std::unique_ptr<Comment>> CommentManager::extractForPost(int postId) {
    std::vector<std::unique_ptr<Comment>> out;
    auto& items = s_.commentRepo().items();
    for (std::size_t i = 0; i < items.size();) {
        if (items[i]->postId() == postId) {
            out.push_back(std::move(items[i]));
            items.erase(items.begin() + static_cast<long>(i));
        } else {
            ++i;
        }
    }
    save();
    return out;
}

void CommentManager::restore(std::vector<std::unique_ptr<Comment>>&& comments) {
    for (auto& c : comments) s_.commentRepo().add(std::move(c));
    comments.clear();
    save();
}

void CommentManager::removeAllFor(int userId) {
    // Replies to the user's comments go with them.
    std::vector<int> doomed;
    for (const auto& c : s_.commentRepo().items())
        if (c->authorId() == userId) {
            doomed.push_back(c->id());
            for (int d : descendantsOf(c->id())) doomed.push_back(d);
        }
    s_.commentRepo().removeIf([&](const Comment& c) { return std::find(doomed.begin(), doomed.end(), c.id()) != doomed.end(); });
    for (const auto& c : s_.commentRepo().items())
        if (c->likedBy(userId)) c->toggleLike(userId);
    save();
}
