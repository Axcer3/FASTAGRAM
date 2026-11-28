#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/ListView.h"

// Home tab (F1, F4, F5): story row, sort chips and the feed in pages ("Load more").
// From here people open stories, post details, chats and the campus board.
class HomeScreen : public Screen {
public:
    explicit HomeScreen(AppContext& ctx);

    std::string title() const override { return "FASTagram"; }
    std::vector<BarAction> barActions() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    int pageSize() const { return ctx_.calm() ? 5 : 8; }

    ListView list_;
    ChipGroup sort_;
    SortMode mode_ = SortMode::Newest;
    int shown_ = 8;
};
