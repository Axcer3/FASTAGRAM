#pragma once
#include <string>

#include "ui/AppContext.h"
#include "ui/widgets/Widget.h"

// One chat message: coloured bubble on the sender's side, delivery status under the latest
// message you sent, reaction chip, and a menu (react, open shared post, unsend) on tap.
class MessageBubble : public Widget {
public:
    MessageBubble(AppContext& ctx, int messageId, bool showStatus);

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    struct Geometry {
        Rect bubble;
        std::vector<std::string> lines;
        float height;
    };
    Geometry geometry(const Rect& b, const Message& m) const;
    std::string contentOf(const Message& m) const;
    Message* message() const { return ctx_.services.messageRepo().find(id_); }

    AppContext& ctx_;
    int id_;
    bool showStatus_;
};
