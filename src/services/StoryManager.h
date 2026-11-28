#pragma once
#include <string>
#include <vector>
#include "core/Result.h"
#include "models/Story.h"
using namespace std;

class Services;

class StoryManager {
public:
    struct Row {
        int authorId;
        vector<Story*> stories;
        bool allSeen;
    };

    explicit StoryManager(Services& s) : s_(s) {}

    Story* add(int authorId, const string& image, const string& caption);
    vector<Row> rowFor(int viewerId) const;
    vector<Story*> activeBy(int authorId, int viewerId) const;
    vector<Story*> highlightsOf(int authorId, int viewerId) const;
    Result addToHighlight(int storyId, int userId, const string& title);
    void markViewed(int storyId, int viewerId);
    Result reply(int storyId, int fromId, const string& text);
    Result remove(int storyId, int userId);

    void purgeExpired();
    void removeAllFor(int userId);
    void save();

private:
    bool mayWatch(int authorId, int viewerId) const;
    Services& s_;
};   