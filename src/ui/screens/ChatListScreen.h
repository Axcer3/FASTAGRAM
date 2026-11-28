#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/ListView.h"

// Chat list (M1, M5): conversations newest first, with a separate Requests folder for
// messages from people you do not follow. The practice partner bot is always at the top.
class ChatListScreen : public Screen {
public:
    explicit ChatListScreen(AppContext& ctx);

    std::string title() const override { return "Messages"; }
    std::vector<BarAction> barActions() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    ListView list_;
    ChipGroup tabs_;
    int tab_ = 0;
};
