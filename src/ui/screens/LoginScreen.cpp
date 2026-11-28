#include "ui/screens/LoginScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Spacer.h"

LoginScreen::LoginScreen(AppContext& ctx, bool addingAccount) : Screen(ctx), adding_(addingAccount) {
    auto user = std::make_unique<TextField>("Username");
    user_ = user.get();
    user->setMaxLength(20);
    auto pass = std::make_unique<TextField>("Password");
    pass_ = pass.get();
    pass->setPassword(true).setMaxLength(64);
    pass->setOnSubmit([this] { submit(); });
    auto err = std::make_unique<Label>("", LabelStyle::Danger, Align::Center);
    error_ = err.get();

    list_.setGap(8);
    list_.add(std::make_unique<Spacer>(adding_ ? 10.f : 70.f));
    list_.add(std::make_unique<Label>("FASTagram", LabelStyle::Title, Align::Center));
    list_.add(std::make_unique<Label>("Share campus moments with your classmates", LabelStyle::Subtle, Align::Center));
    list_.add(std::make_unique<Spacer>(18));
    list_.add(std::move(user), Style::kPad + 6);
    list_.add(std::move(pass), Style::kPad + 6);
    list_.add(std::move(err));
    list_.add(std::make_unique<Button>("Log in", [this] { submit(); }), Style::kPad + 6);
    list_.add(std::make_unique<Button>("Create new account", [this] { ctx_.nav.push(ScreenFactory::makeSignUp(ctx_)); },
                                       ButtonStyle::Text), Style::kPad + 6);
    list_.add(std::make_unique<Spacer>(10));
    list_.add(std::make_unique<Label>("Sample accounts: alice, bilal, drahmed, acm_fast, admin  -  password: password1",
                                      LabelStyle::Subtle, Align::Center));
    user_->requestFocus();
}

void LoginScreen::submit() {
    Result r = ctx_.services.users().login(user_->text(), pass_->text());
    if (!r) {
        error_->setText(r.message());
        pass_->clear();
        return;
    }
    ctx_.nav.setRoot(ScreenFactory::makeMain(ctx_));
    ctx_.nav.refreshAll();
    ctx_.nav.toast(r.message(), ToastKind::Success);
}

void LoginScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void LoginScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
