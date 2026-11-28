#pragma once
#include <functional>
#include <string>

#include "ui/modals/Modal.h"
#include "ui/widgets/Button.h"

// "Are you sure?" box with Cancel and a confirm button.
class ConfirmDialog : public Modal {
public:
    ConfirmDialog(std::string title, std::string message, const std::string& confirmLabel, bool danger,
                  std::function<void()> onConfirm);

    void update(InputState& input, const Rect& column) override;
    void draw(const Rect& column) const override;

private:
    std::string title_, message_;
    Button cancel_, ok_;
    std::function<void()> onConfirm_;
    Rect card_;
};
