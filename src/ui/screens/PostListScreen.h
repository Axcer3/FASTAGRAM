#pragma once
#include <string>

#include "ui/Screen.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/ListView.h"

// The person's own private lists of posts: saved (with collections), archived, and drafts/scheduled.
class PostListScreen : public Screen {
public:
    enum class Mode { Saved, Archive, Drafts };

    PostListScreen(AppContext& ctx, Mode mode);

    std::string title() const override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    Mode mode_;
    ListView list_;
    ChipGroup collections_;
    std::vector<std::string> names_;   // "All" + collection names
    std::string current_;              // selected collection, "" = all
};
