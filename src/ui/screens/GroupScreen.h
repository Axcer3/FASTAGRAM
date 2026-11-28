#pragma once
#include "ui/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/TextField.h"

// One study group: members and a small message board (X4).
class GroupScreen : public Screen {
public:
    GroupScreen(AppContext& ctx, int groupId);

    std::string title() const override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    void send();
    void openMemberMenu(int userId);

    int groupId_;
    ListView list_;
    TextField input_;
    Button sendButton_;
    bool member_ = false;
};
