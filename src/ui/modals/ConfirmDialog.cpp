#include "ui/modals/ConfirmDialog.h"

#include "ui/Gfx.h"
#include "ui/Style.h"

ConfirmDialog::ConfirmDialog(std::string title, std::string message, const std::string& confirmLabel, bool danger,
                             std::function<void()> onConfirm)
    : title_(std::move(title)),
      message_(std::move(message)),
      cancel_("Cancel", [this] { close(); }, ButtonStyle::Secondary),
      ok_(confirmLabel, [this] {
          close();
          if (onConfirm_) onConfirm_();
      }, danger ? ButtonStyle::Danger : ButtonStyle::Primary),
      onConfirm_(std::move(onConfirm)) {}

void ConfirmDialog::update(InputState& in, const Rect& column) {
    auto lines = Gfx::wrap(message_, Style::kFont, std::min(column.w - 32, 400.f) - 32);
    float h = 20 + 28 + static_cast<float>(lines.size()) * 22 + 18 + Style::kButtonHeight + 18;
    card_ = centredCard(column, h);
    float by = card_.bottom() - 18 - Style::kButtonHeight;
    float bw = (card_.w - 48) / 2;
    cancel_.setBounds(Rect{card_.x + 16, by, bw, Style::kButtonHeight});
    ok_.setBounds(Rect{card_.x + 32 + bw, by, bw, Style::kButtonHeight});

    if (in.escape) return close();
    cancel_.update(in);
    if (finished()) return;
    ok_.update(in);
    if (!finished() && in.clickIn(Rect{0, 0, static_cast<float>(Gfx::width()), static_cast<float>(Gfx::height())})) {
        if (!card_.contains(in.mx, in.my)) close();
    }
}

void ConfirmDialog::draw(const Rect&) const {
    Theme& t = Theme::instance();
    drawBackdrop();
    Gfx::fillRound(card_, 14, t.surface());
    Gfx::text(title_, card_.x + 16, card_.y + 18, Style::kFontLarge, t.text(), true);
    float y = card_.y + 18 + 30;
    for (const auto& line : Gfx::wrap(message_, Style::kFont, card_.w - 32)) {
        Gfx::text(line, card_.x + 16, y, Style::kFont, t.subtext());
        y += 22;
    }
    cancel_.draw();
    ok_.draw();
}
