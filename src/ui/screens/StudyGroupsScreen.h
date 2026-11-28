#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ListView.h"

// All study groups, with a way to start a new one (X4).
class StudyGroupsScreen : public Screen {
public:
    explicit StudyGroupsScreen(AppContext& ctx) : Screen(ctx) {}

    std::string title() const override { return "Study groups"; }
    std::vector<BarAction> barActions() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    ListView list_;
};
