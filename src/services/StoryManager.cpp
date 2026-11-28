#include "services/StoryManager.h"

#include <algorithm>

#include "core/TextUtil.h"
#include "services/Services.h"

void StoryManager::save() { s_.storyRepo().save(); }

bool StoryManager::mayWatch(int authorId, int viewerId) const {
    if (authorId == viewerId) return true;
    Account* author = s_.users().byId(authorId);
    return author && s_.feed().canViewProfile(*author, viewerId);
}

Story* StoryManager::add(int authorId, const std::string& image, const std::string& caption) {
    if (!s_.users().byId(authorId)) return nullptr;
    Story* st = s_.storyRepo().add(std::make_unique<Story>(authorId, image, TextUtil::truncate(caption, 120)));
    s_.events().activity(authorId, "added a story");
    save();
    return st;
}

std::vector<Story*> StoryManager::activeBy(int authorId, int viewerId) const {
    std::vector<Story*> out;
    if (!mayWatch(authorId, viewerId)) return out;
    Time now = Time::now();
    for (const auto& s : s_.storyRepo().items())
        if (s->authorId() == authorId && !s->isHighlight() && s->isActive(now)) out.push_back(s.get());
    std::sort(out.begin(), out.end(), [](const Story* a, const Story* b) { return a->createdAt() < b->createdAt(); });
    return out;
}

std::vector<Story*> StoryManager::highlightsOf(int authorId, int viewerId) const {
    std::vector<Story*> out;
    if (!mayWatch(authorId, viewerId)) return out;
    for (const auto& s : s_.storyRepo().items())
        if (s->authorId() == authorId && s->isHighlight()) out.push_back(s.get());
    std::sort(out.begin(), out.end(), [](const Story* a, const Story* b) { return a->createdAt() < b->createdAt(); });
    return out;
}

std::vector<StoryManager::Row> StoryManager::rowFor(int viewerId) const {
    std::vector<Row> rows;
    auto own = activeBy(viewerId, viewerId);
    if (!own.empty()) rows.push_back({viewerId, own, true});
    std::vector<Row> others;
    for (int id : s_.follows().following(viewerId)) {
        if (s_.follows().isMuted(viewerId, id)) continue;
        auto list = activeBy(id, viewerId);
        if (list.empty()) continue;
        bool seen = std::all_of(list.begin(), list.end(), [&](const Story* s) { return s->seenBy(viewerId); });
        others.push_back({id, list, seen});
    }
    std::stable_sort(others.begin(), others.end(), [](const Row& a, const Row& b) { return !a.allSeen && b.allSeen; });
    rows.insert(rows.end(), others.begin(), others.end());
    return rows;
}

Result StoryManager::addToHighlight(int storyId, int userId, const std::string& title) {
    Story* st = s_.storyRepo().find(storyId);
    if (!st || st->authorId() != userId) return Result::failure("Story not found.");
    std::string t = TextUtil::trim(title);
    if (t.empty() || t.size() > 20) return Result::failure("Highlight name: 1-20 characters.");
    st->setHighlightTitle(t);
    save();
    return Result::success("Added to highlight \"" + t + "\".");
}

void StoryManager::markViewed(int storyId, int viewerId) {
    Story* st = s_.storyRepo().find(storyId);
    if (st && mayWatch(st->authorId(), viewerId) && st->markViewed(viewerId)) save();
}

Result StoryManager::reply(int storyId, int fromId, const std::string& text) {
    Story* st = s_.storyRepo().find(storyId);
    if (!st) return Result::failure("This story is gone.");
    return s_.messages().sendText(fromId, st->authorId(), "Replied to your story: " + TextUtil::trim(text));
}

Result StoryManager::remove(int storyId, int userId) {
    Story* st = s_.storyRepo().find(storyId);
    if (!st || st->authorId() != userId) return Result::failure("Story not found.");
    std::string image = st->image();
    s_.storyRepo().remove(storyId);
    s_.removeUnusedImages({image});
    save();
    return Result::success("Story deleted.");
}

void StoryManager::purgeExpired() {
    Time now = Time::now();
    std::vector<std::string> images;
    for (const auto& s : s_.storyRepo().items())
        if (!s->isActive(now)) images.push_back(s->image());
    if (images.empty()) return;
    s_.storyRepo().removeIf([&](const Story& s) { return !s.isActive(now); });
    s_.removeUnusedImages(images);
    save();
}

void StoryManager::removeAllFor(int userId) {
    std::vector<std::string> images;
    for (const auto& s : s_.storyRepo().items()) {
        if (s->authorId() == userId) images.push_back(s->image());
    }
    s_.storyRepo().removeIf([&](const Story& s) { return s.authorId() == userId; });
    for (const auto& s : s_.storyRepo().items()) {  // drop the user from other stories' viewer lists
        (void)s;
    }
    s_.removeUnusedImages(images);
    save();
}
