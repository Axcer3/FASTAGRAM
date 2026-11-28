#pragma once
#include <functional>
#include <string>

#include "ui/Gfx.h"
#include "ui/widgets/Widget.h"

// Text entry: single line (optionally masked) or a growing multi-line box.
// Editing happens at the end of the text: type, Backspace, Ctrl+V, Enter.
class TextField : public Widget {
public:
    explicit TextField(std::string placeholder = "");

    TextField& setPassword(bool p) { password_ = p; return *this; }
    TextField& setMultiline(int maxLines) { maxLines_ = maxLines; return *this; }
    TextField& setMaxLength(std::size_t n) { maxLength_ = n; return *this; }
    TextField& setOnSubmit(std::function<void()> f) { onSubmit_ = std::move(f); return *this; }
    TextField& setText(const std::string& t);
    TextField& setPlaceholder(const std::string& p) { placeholder_ = p; return *this; }

    const std::string& text() const { return text_; }
    void clear() { text_.clear(); }
    void requestFocus() { wantFocus_ = true; }
    bool focused() const { return focused_; }

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    void append(const std::string& s);
    std::string shown() const;

    std::string placeholder_;
    std::string text_;
    bool password_ = false;
    int maxLines_ = 1;          // 1 = single line
    std::size_t maxLength_ = 500;
    std::function<void()> onSubmit_;
    bool focused_ = false;
    bool wantFocus_ = false;
};
