#pragma once
#include <memory>
#include <string>
#include <vector>

#include "ui/AppContext.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/Widget.h"

// Top of a profile page (R1): avatar, counts, name, bio, badges and streak (X8), and the buttons
// that fit the relationship (Edit profile / Saved / Archive / Drafts for you, Follow / Message for others).
// Counts are read once when the header is built; the screen rebuilds it after any change.
class ProfileHeader : public Widget {
public:
    ProfileHeader(AppContext& ctx, int userId);

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    struct Stat {
        std::string label;
        int value;
        bool tappable;
    };
    Rect statRect(std::size_t i) const;
    void placeButtons();
    void addButton(const std::string& label, std::function<void()> fn, ButtonStyle style, int row);

    AppContext& ctx_;
    int userId_;
    bool mine_ = false;
    bool canView_ = true;
    std::vector<Stat> stats_;
    std::vector<std::string> badges_;
    std::vector<std::unique_ptr<Button>> buttons_;
    std::vector<int> rowOf_;
    int rows_ = 0;
    int streak_ = 0;
};
