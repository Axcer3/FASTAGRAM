#pragma once
#include <vector>

#include "ui/AppContext.h"
#include "ui/widgets/Widget.h"

// Horizontal row of story circles at the top of Home (S1). Drag sideways when there are more
// than fit. Holds only account ids; the screen rebuilds it when stories change.
class StoryRow : public Widget {
public:
    explicit StoryRow(AppContext& ctx);

    float preferredHeight(float) const override { return 106; }
    void update(InputState& input) override;
    void draw() const override;

private:
    struct Item {
        int authorId;
        bool own;
        bool hasStories;
        bool seen;
    };
    static constexpr float kItemW = 78;
    Rect circleRect(std::size_t i) const;
    float maxScroll() const;

    AppContext& ctx_;
    std::vector<Item> items_;
    float scrollX_ = 0;
};
