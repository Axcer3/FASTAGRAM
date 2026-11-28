#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "ui/AppContext.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Widget.h"

struct RowAction {
    std::string label;
    ButtonStyle style = ButtonStyle::Secondary;
    std::function<void()> action;
};

// One person in a list: avatar, name, handle and any number of buttons (Follow, Accept, Unblock...).
class UserRow : public Widget {
public:
    UserRow(AppContext& ctx, int userId, std::vector<RowAction> actions = {}, std::function<void()> onTap = {});

    UserRow& setTag(const std::string& tag) { tag_ = tag; return *this; }   // small label such as "Owner"

    // "Follow", "Requested" or "Following" depending on the relationship; empty label for yourself.
    static RowAction followAction(AppContext& ctx, int userId);

    float preferredHeight(float) const override { return 68; }
    void update(InputState& input) override;
    void draw() const override;

private:
    void placeButtons();

    AppContext& ctx_;
    int userId_;
    std::vector<std::unique_ptr<Button>> buttons_;
    std::function<void()> onTap_;
    std::string tag_;
};
