#pragma once
#include "ui/Screen.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/TextField.h"

// First screen of the program (A2). In "adding account" mode it is pushed from Settings
// so a second account can be logged in and switched to later (A7).
class LoginScreen : public Screen {
public:
    LoginScreen(AppContext& ctx, bool addingAccount);

    std::string title() const override { return adding_ ? "Add account" : "Log in"; }
    bool showBar() const override { return adding_; }
    bool showBack() const override { return adding_; }
    void draw() const override;

protected:
    void update(InputState& in) override;

private:
    void submit();

    bool adding_;
    ListView list_;
    TextField* user_ = nullptr;
    TextField* pass_ = nullptr;
    Label* error_ = nullptr;
};
