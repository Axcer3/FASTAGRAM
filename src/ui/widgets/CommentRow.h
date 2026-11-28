#pragma once
#include <functional>
#include <string>

#include "ui/AppContext.h"
#include "ui/widgets/Widget.h"

// One comment or reply, indented by its depth in the thread, with a like heart, "Reply" link,
// a "View N replies / Hide replies" toggle when it holds replies, and a context menu on tap.
class CommentRow : public Widget {
public:
    CommentRow(AppContext& ctx, int commentId, int depth, int replyCount, bool collapsed,
               std::function<void(int)> onReply, std::function<void(int)> onToggleReplies);

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    struct Geometry {
        float indent, textX, textW;
        Rect heart, reply, toggle, avatar, body;
        float metaY, textY;
    };
    Geometry geometry(const Rect& b, const Comment& c) const;
    void openMenu(const Comment& c);
    std::string toggleLabel() const;
    Comment* comment() const { return ctx_.services.commentRepo().find(commentId_); }

    AppContext& ctx_;
    int commentId_;
    int depth_;
    int replyCount_;
    bool collapsed_;
    std::function<void(int)> onReply_;
    std::function<void(int)> onToggle_;
};
