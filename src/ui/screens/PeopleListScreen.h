#pragma once
#include <functional>
#include <string>

#include "ui/Screen.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/TextField.h"

// Lists of people (R2, R3, R5, M1): followers, following, follow requests, blocked accounts,
// and the person picker used to start a chat.
class PeopleListScreen : public Screen {
public:
    enum class Mode { Followers, Following, Requests, Blocked, Pick };

    PeopleListScreen(AppContext& ctx, Mode mode, int userId = 0, std::string title = "", std::function<void(int)> onPick = {});

    std::string title() const override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    Mode mode_;
    int userId_;
    std::string title_;
    std::function<void(int)> onPick_;
    ListView list_;
    TextField search_;
    std::string lastQuery_;
};
