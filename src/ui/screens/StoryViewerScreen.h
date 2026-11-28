#pragma once
#include <string>
#include <vector>

#include "ui/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/TextField.h"

// Full-screen story player (S2-S4): progress bars, tap to skip, auto-advance after five seconds,
// reply box for other people's stories, viewers / highlight / delete for your own.
class StoryViewerScreen : public Screen {
public:
    StoryViewerScreen(AppContext& ctx, int authorId, bool highlights, std::string highlightTitle);

    std::string title() const override { return "Story"; }
    bool showBar() const override { return false; }
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    Story* current() const;
    void show(int index);
    void advance();
    void sendReply();
    Rect controlsRect() const;

    int authorId_;
    bool highlights_;
    std::string title_;
    std::vector<int> ids_;
    int index_ = 0;
    float elapsed_ = 0;
    bool loaded_ = false;
    TextField reply_;
    Button send_, seen_, keep_, delete_;
};
