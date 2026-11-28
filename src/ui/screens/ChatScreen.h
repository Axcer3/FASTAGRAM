#pragma once
#include "ui/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/TextField.h"

// One conversation (M2, M3, M4): bubbles, delivery status, reactions, request banner, input box.
class ChatScreen : public Screen {
public:
    ChatScreen(AppContext& ctx, int otherId);

    std::string title() const override;
    std::vector<BarAction> barActions() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    void send();

    int otherId_;
    ListView list_;
    TextField input_;
    Button sendButton_;
    std::size_t lastCount_ = 0;
};
