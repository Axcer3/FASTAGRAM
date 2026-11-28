#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/TextField.h"

// Account creation (A1, A3, X1): Student accounts need a valid roll number, faculty a
// department, societies a category. The roll number is checked while typing.
class SignUpScreen : public Screen {
public:
    explicit SignUpScreen(AppContext& ctx);

    std::string title() const override { return "Create account"; }
    void draw() const override;

protected:
    void update(InputState& in) override;

private:
    void submit();
    void applyType();

    ListView list_;
    ChipGroup type_;
    TextField name_, user_, extra_, pw_, pw2_;
    Label error_, hint_;
};
