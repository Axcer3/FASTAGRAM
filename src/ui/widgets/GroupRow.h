#pragma once
#include "ui/AppContext.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Widget.h"

// One study group in a list: name, course, member count and a Join / Leave button (X4).
class GroupRow : public Widget {
public:
    GroupRow(AppContext& ctx, int groupId);

    float preferredHeight(float) const override { return 72; }
    void update(InputState& input) override;
    void draw() const override;

private:
    AppContext& ctx_;
    int groupId_;
    Button button_;
};
