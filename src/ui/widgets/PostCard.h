#pragma once
#include <functional>
#include <memory>

#include "ui/AppContext.h"
#include "ui/bodies/PostBody.h"
#include "ui/widgets/Widget.h"

// A post as shown in a feed or on the detail screen: header, kind-specific body (a PostBody
// chosen by the factory), action bar, likes, caption with links, and a comments hint.
// It holds only the post's id and reads live data every frame.
class PostCard : public Widget {
public:
    enum class Mode { Feed, Detail };

    PostCard(AppContext& ctx, int postId, Mode mode, std::function<void()> onCommentTap = {});

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    struct Layout {
        Rect header, media, actions, likes, caption, comments;
        float bottom = 0;
    };
    Layout layoutIn(const Rect& b) const;
    Post* post() const { return ctx_.services.posts().find(postId_); }

    AppContext& ctx_;
    int postId_;
    Mode mode_;
    std::function<void()> onCommentTap_;
    std::unique_ptr<PostBody> body_;
};
