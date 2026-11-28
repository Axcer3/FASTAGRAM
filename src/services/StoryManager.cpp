#include "services/StoryManager.h"
#include "core/TextUtil.h"
#include "services/Services.h"
using namespace std;

void StoryManager::save()
{
    s_.storyRepo().save();
}

bool StoryManager::mayWatch(int authorId, int viewerId) const
{
    if (authorId == viewerId)
        return true;
    Account *author = s_.users().byId(authorId);
    return author && s_.feed().canViewProfile(*author, viewerId);
}

Story *StoryManager::add(int authorId, const string &image, const string &caption)
{
    if (!s_.users().byId(authorId))
        return nullptr;
    Story *st = s_.storyRepo().add(make_unique<Story>(authorId, image, TextUtil::truncate(caption, 120)));
    s_.events().activity(authorId, "added a story");
    save();
    return st;
}

vector<Story *> StoryManager::activeBy(int authorId, int viewerId) const
{
    vector<Story *> out;
    if (!mayWatch(authorId, viewerId))
        return out;
    Time now = Time::now();

    auto &items = s_.storyRepo().items();
    for (int i = 0; i < (int)items.size(); i++)
    {
        if (items[i]->authorId() == authorId && !items[i]->isHighlight() && items[i]->isActive(now))
            out.push_back(items[i].get());
    }

    // Bubble sort by createdAt (ascending)
    for (int i = 0; i < (int)out.size(); i++)
    {
        for (int j = 0; j < (int)out.size() - 1 - i; j++)
        {
            if (!(out[j]->createdAt() < out[j + 1]->createdAt()))
                swap(out[j], out[j + 1]);
        }
    }
    return out;
}

vector<Story *> StoryManager::highlightsOf(int authorId, int viewerId) const
{
    vector<Story *> out;
    if (!mayWatch(authorId, viewerId))
        return out;

    auto &items = s_.storyRepo().items();
    for (int i = 0; i < (int)items.size(); i++)
    {
        if (items[i]->authorId() == authorId && items[i]->isHighlight())
            out.push_back(items[i].get());
    }

    for (int i = 0; i < (int)out.size(); i++)
    {
        for (int j = 0; j < (int)out.size() - 1 - i; j++)
        {
            if (!(out[j]->createdAt() < out[j + 1]->createdAt()))
                swap(out[j], out[j + 1]);
        }
    }
    return out;
}

vector<StoryManager::Row> StoryManager::rowFor(int viewerId) const
{
    vector<Row> rows;
    vector<Story *> own = activeBy(viewerId, viewerId);
    if (!own.empty())
        rows.push_back({viewerId, own, true});

    vector<Row> others;
    vector<int> following = s_.follows().following(viewerId);
    for (int i = 0; i < (int)following.size(); i++)
    {
        int id = following[i];
        if (s_.follows().isMuted(viewerId, id))
            continue;
        vector<Story *> list = activeBy(id, viewerId);
        if (list.empty())
            continue;

        bool seen = true;
        for (int j = 0; j < (int)list.size(); j++)
        {
            if (!list[j]->seenBy(viewerId))
            {
                seen = false;
                break;
            }
        }
        others.push_back({id, list, seen});
    }

    // Bubble sort: unseen stories first
    for (int i = 0; i < (int)others.size(); i++)
    {
        for (int j = 0; j < (int)others.size() - 1 - i; j++)
        {
            if (!others[j].allSeen && others[j + 1].allSeen)
                swap(others[j], others[j + 1]);
        }
    }

    for (int i = 0; i < (int)others.size(); i++)
        rows.push_back(others[i]);
    return rows;
}

Result StoryManager::addToHighlight(int storyId, int userId, const string &title)
{
    Story *st = s_.storyRepo().find(storyId);
    if (!st || st->authorId() != userId)
        return Result::failure("Story not found.");
    string t = TextUtil::trim(title);
    if (t.empty() || t.size() > 20)
        return Result::failure("Highlight name: 1-20 characters.");
    st->setHighlightTitle(t);
    save();
    return Result::success("Added to highlight \"" + t + "\".");
}

void StoryManager::markViewed(int storyId, int viewerId)
{
    Story *st = s_.storyRepo().find(storyId);
    if (st && mayWatch(st->authorId(), viewerId) && st->markViewed(viewerId))
        save();
}

Result StoryManager::reply(int storyId, int fromId, const string &text)
{
    Story *st = s_.storyRepo().find(storyId);
    if (!st)
        return Result::failure("This story is gone.");
    return s_.messages().sendText(fromId, st->authorId(), "Replied to your story: " + TextUtil::trim(text));
}

Result StoryManager::remove(int storyId, int userId)
{
    Story *st = s_.storyRepo().find(storyId);
    if (!st || st->authorId() != userId)
        return Result::failure("Story not found.");
    string image = st->image();
    s_.storyRepo().remove(storyId);
    s_.removeUnusedImages({image});
    save();
    return Result::success("Story deleted.");
}

void StoryManager::purgeExpired()
{
    Time now = Time::now();
    vector<string> images;
    auto &items = s_.storyRepo().items();
    for (int i = 0; i < (int)items.size(); i++)
        if (!items[i]->isActive(now))
            images.push_back(items[i]->image());
    if (images.empty())
        return;
    s_.storyRepo().removeIf([&](const Story &s)
                            { return !s.isActive(now); });
    s_.removeUnusedImages(images);
    save();
}

void StoryManager::removeAllFor(int userId)
{
    vector<string> images;
    auto &items = s_.storyRepo().items();
    for (int i = 0; i < (int)items.size(); i++)
        if (items[i]->authorId() == userId)
            images.push_back(items[i]->image());
    s_.storyRepo().removeIf([&](const Story &s)
                            { return s.authorId() == userId; });
    s_.removeUnusedImages(images);
    save();
}