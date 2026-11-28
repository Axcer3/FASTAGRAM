#pragma once
#include <set>

#include "services/CommentManager.h"
#include "ui/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/TextField.h"

// One post with its comments and replies (I2, I3) and a comment box at the bottom.
class PostDetailScreen : public Screen {
public:
    PostDetailScreen(AppContext& ctx, int postId);

    std::string title() const override { return "Post"; }
    bool handleBack() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    void send();
    void addNode(const CommentNode& node);   // a comment row, then (unless collapsed) its replies

    int postId_;
    ListView list_;
    TextField input_;
    Button sendButton_;
    int replyTo_ = 0;
    std::set<int> collapsed_;   // comments whose replies are hidden
    bool scrollAfterRefresh_ = false;
};
