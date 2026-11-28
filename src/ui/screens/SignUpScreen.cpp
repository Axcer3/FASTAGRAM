#include "ui/screens/SignUpScreen.h"

#include "core/RollNumber.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Spacer.h"
#include "ui/widgets/WidgetRef.h"

namespace {
const char* kTypes[] = {"Student", "Faculty", "Society"};
}

SignUpScreen::SignUpScreen(AppContext& ctx)
    : Screen(ctx),
      type_({"Student", "Faculty", "Society"}, 0, [this](int) { applyType(); }),
      name_("Full name"),
      user_("Username (a-z, 0-9, _ .)"),
      extra_("Roll number (e.g. 23K-0001)"),
      pw_("Password (6+ characters)"),
      pw2_("Repeat password"),
      error_("", LabelStyle::Danger, Align::Center),
      hint_("", LabelStyle::Subtle) {
    name_.setMaxLength(30);
    user_.setMaxLength(20);
    extra_.setMaxLength(40);
    pw_.setPassword(true).setMaxLength(64);
    pw2_.setPassword(true).setMaxLength(64);
    pw2_.setOnSubmit([this] { submit(); });

    list_.setGap(8);
    list_.add(std::make_unique<Label>("I am a...", LabelStyle::Heading));
    list_.add(std::make_unique<WidgetRef>(type_));
    list_.add(std::make_unique<WidgetRef>(name_), Style::kPad);
    list_.add(std::make_unique<WidgetRef>(user_), Style::kPad);
    list_.add(std::make_unique<WidgetRef>(extra_), Style::kPad);
    list_.add(std::make_unique<WidgetRef>(hint_));
    list_.add(std::make_unique<WidgetRef>(pw_), Style::kPad);
    list_.add(std::make_unique<WidgetRef>(pw2_), Style::kPad);
    list_.add(std::make_unique<WidgetRef>(error_));
    list_.add(std::make_unique<Button>("Create account", [this] { submit(); }), Style::kPad);
    list_.add(std::make_unique<Spacer>(30));
    name_.requestFocus();
}

void SignUpScreen::applyType() {
    int t = type_.selected();
    extra_.clear();
    extra_.setPlaceholder(t == 0 ? "Roll number (e.g. 23K-0001)" : (t == 1 ? "Department" : "Category (e.g. Technology)"));
}

void SignUpScreen::submit() {
    if (pw_.text() != pw2_.text()) {
        error_.setText("The two passwords do not match.");
        return;
    }
    std::string type = kTypes[type_.selected()];
    std::string username = user_.text(), password = pw_.text();
    Result r = ctx_.services.users().signUp(type, username, name_.text(), password, extra_.text());
    if (!r) {
        error_.setText(r.message());
        return;
    }
    Result login = ctx_.services.users().login(username, password);
    if (!login) {
        error_.setText(login.message());
        return;
    }
    ctx_.nav.setRoot(ScreenFactory::makeMain(ctx_));
    ctx_.nav.refreshAll();
    ctx_.nav.toast("Welcome to FASTagram, " + ctx_.services.users().nameOf(ctx_.services.users().currentId()) + "!",
                   ToastKind::Success);
}

void SignUpScreen::update(InputState& in) {
    if (type_.selected() == 0) {  // live roll-number validation
        std::string v = extra_.text();
        if (v.empty()) {
            hint_.setText("Format: two digits, campus letter, dash, four digits.");
            hint_.setStyle(LabelStyle::Subtle);
        } else if (RollNumber::isValid(v)) {
            RollNumber r(v);
            hint_.setText("Valid: " + r.campus() + " campus, batch " + std::to_string(r.admissionYear()));
            hint_.setStyle(LabelStyle::Success);
        } else {
            hint_.setText("Not a valid roll number yet (example: 23K-0001).");
            hint_.setStyle(LabelStyle::Danger);
        }
    } else {
        hint_.setText(type_.selected() == 1 ? "Faculty can post notices and create events."
                                            : "Societies can post notices and events and get a public page.");
        hint_.setStyle(LabelStyle::Subtle);
    }
    list_.setBounds(area_);
    list_.update(in);
}

void SignUpScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
