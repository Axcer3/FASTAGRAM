#include "ui/screens/EditProfileScreen.h"

#include "ui/Style.h"
#include "ui/widgets/Spacer.h"
#include "ui/widgets/WidgetRef.h"

EditProfileScreen::EditProfileScreen(AppContext& ctx)
    : Screen(ctx), name_("Display name"), user_("Username"), bio_("Bio (150 characters)"),
      avatarButton_("Change avatar colour", [this] { ++avatarSeed_; }, ButtonStyle::Secondary),
      saveButton_("Save", [this] { save(); }), error_("", LabelStyle::Danger, Align::Center) {
    Account* a = ctx.meAccount();
    if (a) {
        name_.setText(a->displayName());
        user_.setText(a->username());
        bio_.setText(a->bio());
        avatarSeed_ = a->avatarSeed();
    }
    name_.setMaxLength(30);
    user_.setMaxLength(20);
    bio_.setMultiline(4).setMaxLength(150);
    list_.setGap(8);
    list_.setPadding(8, 0);
    list_.add(std::make_unique<Spacer>(84));  // the avatar preview is drawn here
    list_.add(std::make_unique<WidgetRef>(name_), Style::kPad);
    list_.add(std::make_unique<WidgetRef>(user_), Style::kPad);
    list_.add(std::make_unique<WidgetRef>(bio_), Style::kPad);
    list_.add(std::make_unique<WidgetRef>(avatarButton_), Style::kPad);
    list_.add(std::make_unique<WidgetRef>(error_));
    list_.add(std::make_unique<WidgetRef>(saveButton_), Style::kPad);
    list_.add(std::make_unique<Spacer>(30));
}

void EditProfileScreen::save() {
    Services& s = ctx_.services;
    Account* a = ctx_.meAccount();
    if (!a) return;
    Account* other = s.users().byUsername(user_.text());
    if (other && other->id() != a->id()) {
        error_.setText("That username is taken.");
        return;
    }
    if (!a->setDisplayName(name_.text())) { error_.setText("Display name: 1-30 characters."); return; }
    if (!a->setUsername(user_.text())) { error_.setText("Username: 3-20 characters, a-z 0-9 _ ."); return; }
    if (!a->setBio(bio_.text())) { error_.setText("Bio can have at most 150 characters."); return; }
    a->setAvatarSeed(avatarSeed_);
    s.users().save();
    s.events().activity(a->id(), "edited profile");
    ctx_.nav.refreshAll();
    ctx_.nav.toast("Profile saved.", ToastKind::Success);
    ctx_.nav.pop();
}

void EditProfileScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void EditProfileScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
    Account* a = ctx_.meAccount();
    float top = area_.y + 8 - list_.scroll();
    Gfx::avatar(area_.cx(), top + 42, 36, avatarSeed_, a ? a->displayName().substr(0, 1) : "?");
}
