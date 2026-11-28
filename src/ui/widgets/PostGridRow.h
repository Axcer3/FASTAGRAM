#pragma once
#include <vector>

#include "ui/AppContext.h"
#include "ui/widgets/Widget.h"

// Up to three square post thumbnails in a row (Explore grid, profile grid, search results).
class PostGridRow : public Widget {
public:
    PostGridRow(AppContext& ctx, std::vector<int> postIds) : ctx_(ctx), ids_(std::move(postIds)) {}

    float preferredHeight(float width) const override { return (width - 4) / 3 + 2; }
    void update(InputState& input) override;
    void draw() const override;

private:
    Rect cell(std::size_t i) const;

    AppContext& ctx_;
    std::vector<int> ids_;
};
