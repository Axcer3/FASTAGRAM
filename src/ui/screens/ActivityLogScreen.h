#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ListView.h"

// What this account has done, newest last (T5 / D4: reads activity.log).
class ActivityLogScreen : public Screen {
public:
    explicit ActivityLogScreen(AppContext& ctx) : Screen(ctx) {}

    std::string title() const override { return "Activity log"; }
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    ListView list_;
};
