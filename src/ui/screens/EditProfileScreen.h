#pragma once
#include "ui/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/TextField.h"

// Edit name, username, bio and avatar colour (R1, A5).
class EditProfileScreen : public Screen {
public:
    explicit EditProfileScreen(AppContext& ctx);

    std::string title() const override { return "Edit profile"; }
    void draw() const override;

protected:
    void update(InputState& in) override;

private:
    void save();

    ListView list_;
    TextField name_, user_, bio_;
    Button avatarButton_, saveButton_;
    Label error_;
    int avatarSeed_ = 0;
};
