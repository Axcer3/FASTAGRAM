#pragma once
#include <functional>
#include <string>

#include "ui/modals/Modal.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/TextField.h"

// Small dialog asking for one line of text (collection name, new password, ...).
class PromptDialog : public Modal {
public:
    PromptDialog(std::string title, const std::string& placeholder, const std::string& initial, bool password,
                 std::function<void(const std::string&)> onSubmit);

    void update(InputState& input, const Rect& column) override;
    void draw(const Rect& column) const override;

private:
    void submit();

    std::string title_;
    TextField field_;
    Button cancel_, ok_;
    std::function<void(const std::string&)> onSubmit_;
    Rect card_;
    bool focused_ = false;
};
