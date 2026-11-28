#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/ListView.h"

// Campus board (X2-X6): notices, events, lost & found, society pages, and the way into study groups.
class BoardScreen : public Screen {
public:
    explicit BoardScreen(AppContext& ctx);

    std::string title() const override { return "Campus board"; }
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    ListView list_;
    ChipGroup tabs_;
    int tab_ = 0;
};
