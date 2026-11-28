#pragma once
#include <string>
#include <vector>

#include "core/Result.h"
#include "models/Story.h"

class Services;

// Stories (S1-S4) and profile highlights (R5).
class StoryManager {
public:
    struct Row {                       // one circle in the story row
        int authorId;
        std::vector<Story*> stories;   // oldest first
        bool allSeen;
    };

    explicit StoryManager(Services& s) : s_(s) {}

    Story* add(int authorId, const std::string& image, const std::string& caption);
    std::vector<Row> rowFor(int viewerId) const;                  // own stories first, then unseen, then seen
    std::vector<Story*> activeBy(int authorId, int viewerId) const;
    std::vector<Story*> highlightsOf(int authorId, int viewerId) const;
    Result addToHighlight(int storyId, int userId, const std::string& title);
    void markViewed(int storyId, int viewerId);
    Result reply(int storyId, int fromId, const std::string& text);  // arrives as a chat message
    Result remove(int storyId, int userId);

    void purgeExpired();
    void removeAllFor(int userId);
    void save();

private:
    bool mayWatch(int authorId, int viewerId) const;
    Services& s_;
};
