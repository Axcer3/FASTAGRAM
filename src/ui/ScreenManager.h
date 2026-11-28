#pragma once
#include <functional>
#include <memory>
#include <vector>

#include "ui/InputState.h"
#include "ui/Navigator.h"
#include "ui/Screen.h"
#include "ui/ToastManager.h"
#include "ui/modals/Modal.h"

// Owns the screen stack (F3): the root screen (login or the main window) with detail
// screens pushed on top. Draws the shared top bar, the centred 480px column, toasts
// and the active modal. Implements Navigator with every request deferred to the end of
// the frame so callbacks can safely change the stack they run in.
class ScreenManager : public Navigator {
public:
    ScreenManager() = default;

    // Per-frame entry points.
    void update(InputState& input, float dt);
    void draw();

    // Navigator
    void push(std::unique_ptr<Screen> screen) override;
    void pop() override;
    void setRoot(std::unique_ptr<Screen> screen) override;
    void switchTab(int index) override;
    void refreshAll() override;
    void toast(const std::string& message, ToastKind kind = ToastKind::Info) override;
    void confirm(const std::string& title, const std::string& message, const std::string& confirmLabel, bool danger,
                 std::function<void()> onConfirm) override;
    void menu(const std::string& title, std::vector<MenuItem> items) override;
    void prompt(const std::string& title, const std::string& placeholder, const std::string& initial, bool password,
                std::function<void(const std::string&)> onSubmit) override;

    // Inspection (used by shortcuts and tests).
    Screen* top() const { return stack_.empty() ? nullptr : stack_.back().get(); }
    std::size_t depth() const { return stack_.size(); }
    bool modalOpen() const { return modal_ != nullptr; }
    const Rect& column() const { return column_; }
    const ToastManager& toasts() const { return toasts_; }
    void showModal(std::unique_ptr<Modal> m);

    static constexpr float kTabBarSpace = 56.f;  // toasts float above the tab bar

private:
    void later(std::function<void()> op) { pending_.push_back(std::move(op)); }
    void applyPending();
    void drawTooltip() const;
    void handleBar(InputState& input);
    void goBack();
    Rect contentArea(const Screen& s) const;

    std::vector<std::unique_ptr<Screen>> stack_;
    std::unique_ptr<Modal> modal_;
    std::vector<std::function<void()>> pending_;
    ToastManager toasts_;
    Rect column_;

    // tooltip state: shown once the mouse has rested on the same control for a moment
    std::string tipText_, tipShown_;
    Rect tipRect_;
    float tipTimer_ = 0;
    float mouseX_ = 0, mouseY_ = 0;
};
