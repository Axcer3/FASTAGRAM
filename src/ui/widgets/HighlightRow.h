#pragma once
#include <string>
#include <vector>

#include "ui/AppContext.h"
#include "ui/widgets/Widget.h"

// Row of story highlights on a profile (R5). Each circle plays the stories saved under that title.
class HighlightRow : public Widget {
public:
    HighlightRow(AppContext& ctx, int ownerId);

    bool empty() const { return titles_.empty(); }
    float preferredHeight(float) const override { return 100; }
    void update(InputState& input) override;
    void draw() const override;

private:
    Rect circle(std::size_t i) const;

    AppContext& ctx_;
    int ownerId_;
    std::vector<std::string> titles_;
};
