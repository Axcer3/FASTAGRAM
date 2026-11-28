#include "ui/ScreenManager.h"

#include <algorithm>
#include <cmath>

#include "ui/Style.h"
#include "ui/modals/ConfirmDialog.h"
#include "ui/modals/MenuDialog.h"
#include "ui/modals/PromptDialog.h"

namespace {
constexpr float kActionW = 44;
}

Rect ScreenManager::contentArea(const Screen& s) const {
    if (!s.showBar()) return column_;
    return Rect{column_.x, column_.y + Style::kBarHeight, column_.w, column_.h - Style::kBarHeight};
}

void ScreenManager::update(InputState& in, float dt) {
    float w = static_cast<float>(Gfx::width()), h = static_cast<float>(Gfx::height());
    float cw = std::min(Style::kColumnWidth, w);
    column_ = Rect{(w - cw) / 2, 0, cw, h};
    toasts_.update(dt);

    if (modal_) {
        modal_->update(in, column_);
        if (modal_->finished()) modal_.reset();  // before the queue runs, so a callback may open another modal
    } else if (top()) {
        if (in.escape) {
            if (in.anyFocus()) in.clearFocus();
            else goBack();
        }
        handleBar(in);
        if (Screen* t = top()) t->frame(in, contentArea(*t));
    }
    // Shared hover behaviour: whatever the widgets asked for this frame becomes the mouse pointer and tooltip.
    Gfx::setCursor(in.cursor());
    if (!in.tooltip().empty() && in.tooltip() == tipText_ && std::abs(in.mx - mouseX_) < 4 && std::abs(in.my - mouseY_) < 4)
        tipTimer_ += dt;
    else
        tipTimer_ = 0;
    tipText_ = in.tooltip();
    tipRect_ = in.tooltipRect();
    mouseX_ = in.mx;
    mouseY_ = in.my;
    tipShown_ = tipTimer_ >= 0.5f ? tipText_ : std::string();
    applyPending();
}

void ScreenManager::handleBar(InputState& in) {
    Screen* s = top();
    if (!s || !s->showBar()) return;
    if (s->showBack()) {
        Rect back{column_.x, 0, kActionW + 8, Style::kBarHeight};
        in.requestTooltip(back, "Back");
        if (in.clickIn(back)) {
            goBack();
            return;
        }
    }
    float x = column_.right() - 8;
    for (auto& a : s->barActions()) {
        x -= kActionW;
        in.requestTooltip(Rect{x, 0, kActionW, Style::kBarHeight}, Gfx::iconName(a.icon));
        if (in.clickIn(Rect{x, 0, kActionW, Style::kBarHeight}) && a.action) {
            a.action();
            return;
        }
    }
}

void ScreenManager::goBack() {
    Screen* s = top();
    if (!s) return;
    if (s->handleBack()) return;
    if (stack_.size() > 1 && s->showBack()) pop();
}

void ScreenManager::draw() {
    Theme& t = Theme::instance();
    Gfx::fillRect(column_, t.background());
    // thin edges so the column reads as a phone-like surface on wide windows
    if (column_.x > 0) {
        Gfx::line(column_.x, 0, column_.x, column_.h, 1, t.border());
        Gfx::line(column_.right(), 0, column_.right(), column_.h, 1, t.border());
    }
    if (Screen* s = top()) {
        s->draw();
        if (s->showBar()) {
            Rect bar{column_.x, 0, column_.w, Style::kBarHeight};
            Gfx::fillRect(bar, t.surface());
            Gfx::line(bar.x, bar.bottom(), bar.right(), bar.bottom(), 1, t.border());
            float titleX = bar.x + Style::kPad;
            if (s->showBack()) {
                Gfx::icon(Icon::Back, Rect{bar.x + 10, 14, 24, 24}, t.text(), 2.2f);
                titleX = bar.x + 46;
            }
            auto actions = s->barActions();
            float actionsW = static_cast<float>(actions.size()) * kActionW + 8;
            Gfx::textIn(Rect{titleX, 0, bar.w - (titleX - bar.x) - actionsW, Style::kBarHeight}, s->title(),
                        Style::kFontLarge, t.text(), Align::Left, true);
            float x = bar.right() - 8;
            for (const auto& a : actions) {
                x -= kActionW;
                Gfx::icon(a.icon, Rect{x + 10, 14, 24, 24}, t.text(), 2.2f);
                Gfx::badge(x + 34, 14, a.badge, t.like());
            }
        }
    }
    toasts_.draw(column_, kTabBarSpace);
    if (modal_) modal_->draw(column_);
    if (!tipShown_.empty()) drawTooltip();
}

void ScreenManager::drawTooltip() const {
    const float size = Style::kFontSmall + 1;
    float w = Gfx::textWidth(tipShown_, size) + 20, h = 26;
    float x = std::clamp(mouseX_ + 12, column_.x + 4, column_.right() - w - 4);
    float y = mouseY_ + 22;
    if (y + h > static_cast<float>(Gfx::height()) - 4) y = mouseY_ - h - 8;   // no room below: show above the pointer
    Rect box{x, y, w, h};
    Gfx::fillRound(box, 6, Rgba{30, 30, 36, 235});
    Gfx::textIn(box, tipShown_, size, Rgba{255, 255, 255, 255}, Align::Center);
}

void ScreenManager::applyPending() {
    // Operations queued while we run may queue more, so take the list first.
    auto ops = std::move(pending_);
    pending_.clear();
    for (auto& op : ops) op();
}

void ScreenManager::push(std::unique_ptr<Screen> screen) {
    auto holder = std::make_shared<std::unique_ptr<Screen>>(std::move(screen));
    later([this, holder] {
        stack_.push_back(std::move(*holder));
        stack_.back()->onEnter();
    });
}

void ScreenManager::pop() {
    later([this] {
        if (stack_.size() <= 1) return;
        stack_.pop_back();
        stack_.back()->onEnter();
    });
}

void ScreenManager::setRoot(std::unique_ptr<Screen> screen) {
    auto holder = std::make_shared<std::unique_ptr<Screen>>(std::move(screen));
    later([this, holder] {
        stack_.clear();
        stack_.push_back(std::move(*holder));
        stack_.back()->onEnter();
    });
}

void ScreenManager::switchTab(int index) {
    later([this, index] {
        while (stack_.size() > 1) stack_.pop_back();
        if (!stack_.empty()) {
            stack_.back()->selectTab(index);
            stack_.back()->onEnter();
        }
    });
}

void ScreenManager::refreshAll() {
    later([this] {
        for (auto& s : stack_) s->markDirty();
    });
}

void ScreenManager::toast(const std::string& message, ToastKind kind) { toasts_.show(message, kind); }

void ScreenManager::showModal(std::unique_ptr<Modal> m) {
    auto holder = std::make_shared<std::unique_ptr<Modal>>(std::move(m));
    later([this, holder] { modal_ = std::move(*holder); });
}

void ScreenManager::confirm(const std::string& title, const std::string& message, const std::string& confirmLabel,
                            bool danger, std::function<void()> onConfirm) {
    showModal(std::make_unique<ConfirmDialog>(title, message, confirmLabel, danger, std::move(onConfirm)));
}

void ScreenManager::menu(const std::string& title, std::vector<MenuItem> items) {
    showModal(std::make_unique<MenuDialog>(title, std::move(items)));
}

void ScreenManager::prompt(const std::string& title, const std::string& placeholder, const std::string& initial,
                           bool password, std::function<void(const std::string&)> onSubmit) {
    showModal(std::make_unique<PromptDialog>(title, placeholder, initial, password, std::move(onSubmit)));
}
