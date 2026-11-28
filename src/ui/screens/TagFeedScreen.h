#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ListView.h"

// All visible posts that use one hashtag (P6, Q2).
class TagFeedScreen : public Screen {
public:
    TagFeedScreen(AppContext& ctx, std::string tag) : Screen(ctx), tag_(std::move(tag)) {}

    std::string title() const override { return tag_[0] == '#' ? tag_ : "#" + tag_; }
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    std::string tag_;
    ListView list_;
};
