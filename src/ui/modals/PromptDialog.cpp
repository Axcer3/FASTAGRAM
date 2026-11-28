#include "ui/modals/PromptDialog.h"

#include "ui/Gfx.h"
#include "ui/Style.h"

PromptDialog::PromptDialog(std::string title, const std::string& placeholder, const std::string& initial, bool password,
                           std::function<void(const std::string&)> onSubmit)
    : title_(std::move(title)),
      field_(placeholder),
      cancel_("Cancel", [this] { close(); }, ButtonStyle::Secondary),
      ok_("OK", [this] { submit(); }),
      onSubmit_(std::move(onSubmit)) {
    field_.setPassword(password).setText(initial);
    field_.setOnSubmit([this] { submit(); });
}

void PromptDialog::submit() {
    std::string value = field_.text();
    close();
    if (onSubmit_) onSubmit_(value);
}

void PromptDialog::update(InputState& in, const Rect& column) {
    card_ = centredCard(column, 20 + 28 + Style::kFieldHeight + 18 + Style::kButtonHeight + 18);
    field_.setBounds(Rect{card_.x + 16, card_.y + 52, card_.w - 32, Style::kFieldHeight});
    float by = card_.bottom() - 18 - Style::kButtonHeight;
    float bw = (card_.w - 48) / 2;
    cancel_.setBounds(Rect{card_.x + 16, by, bw, Style::kButtonHeight});
    ok_.setBounds(Rect{card_.x + 32 + bw, by, bw, Style::kButtonHeight});

    if (!focused_) {
        field_.requestFocus();
        focused_ = true;
    }
    if (in.escape) return close();
    field_.update(in);
    if (finished()) return;
    cancel_.update(in);
    if (finished()) return;
    ok_.update(in);
}

void PromptDialog::draw(const Rect&) const {
    Theme& t = Theme::instance();
    drawBackdrop();
    Gfx::fillRound(card_, 14, t.surface());
    Gfx::text(title_, card_.x + 16, card_.y + 18, Style::kFontLarge, t.text(), true);
    field_.draw();
    cancel_.draw();
    ok_.draw();
}
