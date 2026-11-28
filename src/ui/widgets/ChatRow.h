#pragma once
#include <string>

#include "ui/AppContext.h"
#include "ui/widgets/Widget.h"

// One conversation in the chat list: person, last message, time and unread count.
class ChatRow : public Widget {
public:
    ChatRow(AppContext& ctx, int otherId, std::string lastText, std::string lastTime, int unread, bool request);

    float preferredHeight(float) const override { return 70; }
    void update(InputState& input) override;
    void draw() const override;

private:
    AppContext& ctx_;
    int otherId_;
    std::string lastText_, lastTime_;
    int unread_;
    bool request_;
};
