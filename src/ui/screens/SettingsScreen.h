#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/ListView.h"

// Settings (T1-T5, A3-A7, D2, D5): appearance, privacy, wellbeing, accounts, shortcuts to saved items, data tools.
class SettingsScreen : public Screen {
public:
    explicit SettingsScreen(AppContext& ctx);

    std::string title() const override { return "Settings"; }
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    void addButton(const std::string& label, std::function<void()> action, bool danger = false);
    void changePassword();
    void switchAccount();
    void restoreBackup();
    void logout();
    void deleteAccount();
    static std::string shortcutsText();

    ListView list_;
    ChipGroup reminder_;
};
