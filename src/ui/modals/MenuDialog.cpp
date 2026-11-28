#include "ui/modals/MenuDialog.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/Style.h"

MenuDialog::MenuDialog(std::string title, std::vector<MenuItem> items)
    : title_(std::move(title)), items_(std::move(items)) {}

void MenuDialog::update(InputState& in, const Rect& column) {
    float rows = static_cast<float>(items_.size()) + 1;  // + Cancel
    float h = std::min(static_cast<float>(Gfx::height()) - 40, (title_.empty() ? 0.f : 40.f) + rows * kRow + 12);
    sheet_ = Rect{column.x, static_cast<float>(Gfx::height()) - h, column.w, h};
    if (in.escape) return close();

    float y = sheet_.y + (title_.empty() ? 6.f : 40.f);
    for (auto& item : items_) {
        Rect row{sheet_.x, y, sheet_.w, kRow};
        if (in.clickIn(row)) {
            close();
            if (item.action) item.action();
            return;
        }
        y += kRow;
    }
    if (in.clickIn(Rect{sheet_.x, y, sheet_.w, kRow})) return close();            // Cancel row
    if (in.clickIn(Rect{0, 0, static_cast<float>(Gfx::width()), static_cast<float>(Gfx::height())})) close();  // outside
}

void MenuDialog::draw(const Rect&) const {
    Theme& t = Theme::instance();
    drawBackdrop();
    Gfx::fillRound(Rect{sheet_.x, sheet_.y, sheet_.w, sheet_.h + 20}, 16, t.surface());
    float y = sheet_.y + 6;
    if (!title_.empty()) {
        Gfx::textIn(Rect{sheet_.x + 16, sheet_.y + 6, sheet_.w - 32, 30}, title_, Style::kFont, t.subtext(), Align::Center);
        y = sheet_.y + 40;
    }
    for (const auto& item : items_) {
        Gfx::line(sheet_.x + 16, y, sheet_.right() - 16, y, 1, t.border());
        Gfx::textIn(Rect{sheet_.x + 20, y, sheet_.w - 40, kRow}, item.label, Style::kFont,
                    item.danger ? t.danger() : t.text(), Align::Left);
        y += kRow;
    }
    Gfx::line(sheet_.x + 16, y, sheet_.right() - 16, y, 1, t.border());
    Gfx::textIn(Rect{sheet_.x + 20, y, sheet_.w - 40, kRow}, "Cancel", Style::kFont, t.subtext(), Align::Left);
}
