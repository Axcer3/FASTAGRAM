#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ListView.h"

// Profile page (R1): header, highlights and the post grid; society accounts also list their
// notices and events (X5). userId 0 means "the logged-in person" (the Profile tab).
class ProfileScreen : public Screen {
public:
    ProfileScreen(AppContext& ctx, int userId);

    std::string title() const override;
    bool showBack() const override { return userId_ != 0; }
    std::vector<BarAction> barActions() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    int target() const { return userId_ != 0 ? userId_ : ctx_.me(); }

    int userId_;
    ListView list_;
};
