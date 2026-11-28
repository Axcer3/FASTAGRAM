#pragma once
#include <functional>
#include <string>
#include <vector>

#include "ui/widgets/Widget.h"

// Row(s) of selectable chips; wraps onto more lines when the width runs out.
// Used for tabs, sort order, post types, filters and time choices.
class ChipGroup : public Widget {
public:
    ChipGroup(std::vector<std::string> items, int selected, std::function<void(int)> onChange);

    int selected() const { return selected_; }
    void select(int i) { selected_ = i; }
    void setItems(std::vector<std::string> items) { items_ = std::move(items); }

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    std::vector<Rect> layout(float originX, float originY, float width, float& totalHeight) const;

    std::vector<std::string> items_;
    int selected_;
    std::function<void(int)> onChange_;
};
