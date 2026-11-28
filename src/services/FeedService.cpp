#include "services/FeedService.h"

#include <algorithm>

#include "core/TextUtil.h"
#include "models/EventPost.h"
#include "models/LostFoundPost.h"
#include "services/Services.h"

void FeedService::sortPosts(std::vector<Post*>& posts, SortMode mode) {
    switch (mode) {
        case SortMode::Newest: std::sort(posts.begin(), posts.end(), NewestFirst()); break;
        case SortMode::Oldest: std::sort(posts.begin(), posts.end(), OldestFirst()); break;
        case SortMode::MostLiked: std::sort(posts.begin(), posts.end(), MostLiked()); break;
    }
}

bool FeedService::canViewProfile(const Account& owner, int viewerId) const {
    if (owner.id() == viewerId) return true;
    if (s_.follows().blockedEither(viewerId, owner.id())) return false;
    return !owner.isPrivate() || s_.follows().isFollowing(viewerId, owner.id());
}

bool FeedService::canView(const Post& post, int viewerId) const {
    if (post.authorId() == viewerId) return true;
    Time now = Time::now();
    if (!post.isPublished(now) || post.archived()) return false;
    if (!post.visibleTo(viewerId, now)) return false;
    Account* author = s_.users().byId(post.authorId());
    return author && canViewProfile(*author, viewerId);
}

bool FeedService::listable(const Post& post, int viewerId, const Time& now) const {
    return post.isPublished(now) && !post.archived() && canView(post, viewerId);
}

std::vector<Post*> FeedService::home(int viewerId, SortMode mode) const {
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items()) {
        if (!listable(*p, viewerId, now)) continue;
        int a = p->authorId();
        if (a != viewerId && s_.follows().isMuted(viewerId, a)) continue;
        bool wanted = a == viewerId || s_.follows().isFollowing(viewerId, a) || p->kind() == PostKind::Notice;
        if (wanted) out.push_back(p.get());
    }
    sortPosts(out, mode);
    return out;
}

std::vector<Post*> FeedService::explore(int viewerId) const {
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items()) {
        if (p->authorId() == viewerId || !listable(*p, viewerId, now)) continue;
        if (s_.follows().isMuted(viewerId, p->authorId())) continue;
        out.push_back(p.get());
    }
    sortPosts(out, SortMode::MostLiked);
    return out;
}

std::vector<Post*> FeedService::byTag(const std::string& tag, int viewerId) const {
    std::string t = TextUtil::lower(tag);
    if (!t.empty() && t[0] == '#') t.erase(0, 1);
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items()) {
        if (!listable(*p, viewerId, now)) continue;
        auto tags = p->hashtags();
        if (std::find(tags.begin(), tags.end(), t) != tags.end()) out.push_back(p.get());
    }
    sortPosts(out, SortMode::Newest);
    return out;
}

std::vector<Post*> FeedService::search(const std::string& query, int viewerId) const {
    std::string q = TextUtil::trim(query);
    if (q.empty()) return {};
    if (q[0] == '#') return byTag(q, viewerId);
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items()) {
        if (!listable(*p, viewerId, now)) continue;
        if (TextUtil::containsNoCase(p->caption(), q) || TextUtil::containsNoCase(p->detailLine(), q))
            out.push_back(p.get());
    }
    sortPosts(out, SortMode::Newest);
    return out;
}

std::vector<Post*> FeedService::profile(int ownerId, int viewerId) const {
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items()) {
        if (p->authorId() != ownerId) continue;
        if (ownerId == viewerId ? (!p->isPublished(now) || p->archived()) : !listable(*p, viewerId, now)) continue;
        out.push_back(p.get());
    }
    std::sort(out.begin(), out.end(), [](const Post* a, const Post* b) {
        if (a->pinned() != b->pinned()) return a->pinned();
        return NewestFirst()(a, b);
    });
    return out;
}

std::vector<Post*> FeedService::archived(int ownerId) const {
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items())
        if (p->authorId() == ownerId && p->archived() && !p->draft()) out.push_back(p.get());
    sortPosts(out, SortMode::Newest);
    return out;
}

std::vector<Post*> FeedService::drafts(int ownerId) const {
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items())
        if (p->authorId() == ownerId && !p->isPublished(now)) out.push_back(p.get());
    sortPosts(out, SortMode::Newest);
    return out;
}

std::vector<Post*> FeedService::saved(int userId) const {
    std::vector<Post*> out;
    Account* me = s_.users().byId(userId);
    if (!me) return out;
    for (int id : me->savedPosts()) {
        Post* p = s_.postRepo().find(id);
        if (p && canView(*p, userId) && !p->archived()) out.push_back(p);
    }
    return out;
}

std::vector<Post*> FeedService::board(PostKind kind, int viewerId) const {
    Time now = Time::now();
    std::vector<Post*> out;
    for (const auto& p : s_.postRepo().items())
        if (p->kind() == kind && listable(*p, viewerId, now)) out.push_back(p.get());
    if (kind == PostKind::Event) {
        std::sort(out.begin(), out.end(), [&](const Post* a, const Post* b) {
            auto* ea = static_cast<const EventPost*>(a);
            auto* eb = static_cast<const EventPost*>(b);
            if (ea->isOver(now) != eb->isOver(now)) return !ea->isOver(now);
            return ea->startsAt() < eb->startsAt();
        });
    } else if (kind == PostKind::LostFound) {
        std::sort(out.begin(), out.end(), [](const Post* a, const Post* b) {
            bool ra = static_cast<const LostFoundPost*>(a)->isClaimed();
            bool rb = static_cast<const LostFoundPost*>(b)->isClaimed();
            return ra != rb ? !ra : NewestFirst()(a, b);
        });
    } else {
        sortPosts(out, SortMode::Newest);
    }
    return out;
}
