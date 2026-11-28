#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ListView.h"

// Notifications tab (N1, N2): newest first, unread highlighted, tap to open the target.
class NotificationsScreen : public Screen {
public:
    explicit NotificationsScreen(AppContext& ctx) : Screen(ctx) {}

    std::string title() const override { return "Notifications"; }
    std::vector<BarAction> barActions() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    ListView list_;
};
