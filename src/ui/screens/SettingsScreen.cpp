#include "ui/screens/SettingsScreen.h"

#include "core/Session.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/Spacer.h"
#include "ui/widgets/Toggle.h"
#include "ui/widgets/WidgetRef.h"

namespace {
const int kReminderMinutes[] = {0, 15, 30, 60};
}

SettingsScreen::SettingsScreen(AppContext& ctx)
    : Screen(ctx), reminder_({"Off", "15 min", "30 min", "1 hour"}, 0, [this](int i) {
          if (Account* a = ctx_.meAccount()) {
              a->setReminderMinutes(kReminderMinutes[i]);
              ctx_.services.users().save();
              ctx_.services.usage().resetReminder();
              ctx_.nav.toast(i == 0 ? "Usage reminders are off." : "You will be reminded every " + std::to_string(kReminderMinutes[i]) + " minutes.");
          }
      }) {}

void SettingsScreen::addButton(const std::string& label, std::function<void()> action, bool danger) {
    list_.add(std::make_unique<Button>(label, std::move(action), danger ? ButtonStyle::Danger : ButtonStyle::Secondary), Style::kPad);
}

void SettingsScreen::refresh() {
    list_.clear();
    Services& s = ctx_.services;
    Account* a = ctx_.meAccount();
    if (!a) return;
    list_.setGap(8);
    list_.setPadding(4, 0);

    list_.add(std::make_unique<Label>("Appearance and wellbeing", LabelStyle::Heading));
    list_.add(std::make_unique<Toggle>("Dark theme", a->darkTheme(), [this](bool v) {
        Account* me = ctx_.meAccount();
        if (!me) return;
        me->setDarkTheme(v);
        Theme::instance().setDark(v);  // instant (T1)
        ctx_.services.users().save();
    }));
    list_.add(std::make_unique<Toggle>("Calm mode", a->calmMode(), [this](bool v) {
        Account* me = ctx_.meAccount();
        if (!me) return;
        me->setCalmMode(v);
        ctx_.services.users().save();
        ctx_.nav.refreshAll();
    }, "Hides like counts, badges and the story row."));
    int sel = 0;
    for (int i = 0; i < 4; ++i)
        if (kReminderMinutes[i] == a->reminderMinutes()) sel = i;
    reminder_.select(sel);
    list_.add(std::make_unique<Label>("Remind me to take a break every...", LabelStyle::Body));
    list_.add(std::make_unique<WidgetRef>(reminder_));
    list_.add(std::make_unique<Label>("Time in FASTagram this session: " + std::to_string(s.usage().minutes()) + " min", LabelStyle::Subtle));

    list_.add(std::make_unique<Label>("Privacy", LabelStyle::Heading));
    list_.add(std::make_unique<Toggle>("Private account", a->isPrivate(), [this](bool v) {
        Account* me = ctx_.meAccount();
        if (!me) return;
        me->setPrivate(v);
        ctx_.services.users().save();
        ctx_.nav.refreshAll();
    }, "Only approved followers see your posts and stories."));
    int requests = static_cast<int>(s.follows().requestsFor(ctx_.me()).size());
    addButton(requests ? "Follow requests (" + std::to_string(requests) + ")" : "Follow requests", [this] { ScreenFactory::openFollowRequests(ctx_); });
    addButton("Blocked accounts", [this] { ScreenFactory::openBlocked(ctx_); });

    list_.add(std::make_unique<Label>("Your content", LabelStyle::Heading));
    addButton("Edit profile", [this] { ScreenFactory::openEditProfile(ctx_); });
    addButton("Saved posts", [this] { ScreenFactory::openSavedPosts(ctx_); });
    addButton("Archive", [this] { ScreenFactory::openArchive(ctx_); });
    addButton("Drafts and scheduled posts", [this] { ScreenFactory::openDrafts(ctx_); });
    addButton("Study groups", [this] { ScreenFactory::openStudyGroups(ctx_); });
    addButton("Activity log", [this] { ScreenFactory::openActivityLog(ctx_); });

    list_.add(std::make_unique<Label>("Account", LabelStyle::Heading));
    addButton("Change password", [this] { changePassword(); });
    addButton("Add another account", [this] { ScreenFactory::openLogin(ctx_, true); });
    addButton("Switch account", [this] { switchAccount(); });
    addButton("Log out", [this] { logout(); });

    list_.add(std::make_unique<Label>("Data", LabelStyle::Heading));
    addButton("Back up now", [this] {
        Result r = ctx_.services.backup().backup();
        ctx_.nav.toast(r.message().empty() ? (r ? "Backup created." : "Backup failed.") : r.message(), r ? ToastKind::Success : ToastKind::Error);
    });
    addButton("Restore a backup", [this] { restoreBackup(); });
    addButton("Export my data (text file)", [this] {
        Result r = ctx_.services.exporter().exportSummary(ctx_.me());
        ctx_.nav.toast(r.message().empty() ? (r ? "Exported." : "Export failed.") : r.message(), r ? ToastKind::Success : ToastKind::Error);
    });
    addButton("Keyboard shortcuts", [this] { ctx_.nav.confirm("Keyboard shortcuts", shortcutsText(), "Got it", false, [] {}); });

    list_.add(std::make_unique<Spacer>(6));
    addButton("Delete my account", [this] { deleteAccount(); }, true);
    list_.add(std::make_unique<Spacer>(30));
}

std::string SettingsScreen::shortcutsText() {
    return "Esc: go back   Ctrl+N: new post   Ctrl+1..5: switch tab   F5: refresh   Ctrl+D: dark theme   F11: full screen   F1: this help";
}

void SettingsScreen::changePassword() {
    ctx_.nav.prompt("Current password", "", "", true, [this](const std::string& oldPw) {
        ctx_.nav.prompt("New password (6+ characters)", "", "", true, [this, oldPw](const std::string& newPw) {
            Result r = ctx_.services.users().changePassword(ctx_.me(), oldPw, newPw);
            ctx_.nav.toast(r.message().empty() ? (r ? "Password changed." : "Could not change the password.") : r.message(),
                           r ? ToastKind::Success : ToastKind::Error);
        });
    });
}

void SettingsScreen::switchAccount() {
    std::vector<MenuItem> items;
    for (int id : Session::instance().remembered()) {
        if (id == ctx_.me() || !ctx_.services.users().byId(id)) continue;
        items.push_back(MenuItem{ctx_.services.users().handleOf(id), false, [this, id] {
            Result r = ctx_.services.users().switchTo(id);
            if (!r) {
                ctx_.nav.toast(r.message(), ToastKind::Error);
                return;
            }
            ctx_.nav.setRoot(ScreenFactory::makeMain(ctx_));
            ctx_.nav.refreshAll();
            ctx_.nav.toast(r.message(), ToastKind::Success);
        }});
    }
    if (items.empty()) {
        ctx_.nav.toast("No other account is logged in. Use \"Add another account\" first.", ToastKind::Info);
        return;
    }
    ctx_.nav.menu("Switch account", std::move(items));
}

void SettingsScreen::restoreBackup() {
    auto names = ctx_.services.backup().list();
    if (names.empty()) {
        ctx_.nav.toast("There are no backups yet.", ToastKind::Info);
        return;
    }
    std::vector<MenuItem> items;
    for (std::size_t i = 0; i < names.size() && i < 8; ++i) {
        std::string name = names[i];
        items.push_back(MenuItem{name, true, [this, name] {
            ctx_.nav.confirm("Restore backup", "Replace the current data with " + name + "? Changes made after the backup are lost.",
                             "Restore", true, [this, name] {
                Result r = ctx_.services.backup().restore(name);
                ctx_.nav.toast(r.message().empty() ? (r ? "Restored." : "Restore failed.") : r.message(), r ? ToastKind::Success : ToastKind::Error);
                if (!ctx_.services.users().byId(ctx_.me())) {   // the logged-in account is not in the backup
                    ctx_.services.users().logout();
                    ctx_.nav.setRoot(ScreenFactory::makeLogin(ctx_));
                }
                ctx_.nav.refreshAll();
            });
        }});
    }
    ctx_.nav.menu("Restore a backup", std::move(items));
}

void SettingsScreen::logout() {
    ctx_.services.users().logout();
    Theme::instance().setDark(false);
    ctx_.nav.setRoot(ScreenFactory::makeLogin(ctx_));
    ctx_.nav.refreshAll();
}

void SettingsScreen::deleteAccount() {
    ctx_.nav.confirm("Delete account", "This removes your profile, posts, comments, stories and messages for good. It cannot be undone.",
                     "Delete", true, [this] {
        Result r = ctx_.services.users().deleteAccount(ctx_.me());
        if (!r) {
            ctx_.nav.toast(r.message(), ToastKind::Error);
            return;
        }
        ctx_.services.users().logout();
        Theme::instance().setDark(false);
        ctx_.nav.setRoot(ScreenFactory::makeLogin(ctx_));
        ctx_.nav.refreshAll();
        ctx_.nav.toast("Your account was deleted.", ToastKind::Info);
    });
}

void SettingsScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void SettingsScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
