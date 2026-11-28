#pragma once
#include <string>
#include <vector>

#include "ui/Navigator.h"
#include "ui/modals/Modal.h"

// Bottom sheet listing actions: the context menu of posts, comments and messages (I6).
class MenuDialog : public Modal {
public:
    MenuDialog(std::string title, std::vector<MenuItem> items);

    void update(InputState& input, const Rect& column) override;
    void draw(const Rect& column) const override;

private:
    static constexpr float kRow = 48;
    Rect sheet_;
    std::string title_;
    std::vector<MenuItem> items_;
};
