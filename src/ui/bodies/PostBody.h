#pragma once
#include <memory>

#include "models/Post.h"
#include "ui/AppContext.h"
#include "ui/InputState.h"
#include "ui/Rect.h"

// The "content" part of a post card. One subclass per kind of post (photo, text, poll,
// notice, event, lost & found, time capsule); PostCard only ever talks to this interface.
// A body looks its post up by id every frame, so it never holds a dangling pointer when
// the post is deleted somewhere else.
class PostBody {
public:
    PostBody(AppContext& ctx, int postId) : ctx_(ctx), postId_(postId) {}
    virtual ~PostBody() = default;

    virtual float height(float width) const = 0;
    virtual bool update(InputState& input, const Rect& area) { (void)input; (void)area; return false; }  // true = click used
    virtual void draw(const Rect& area) const = 0;
    virtual bool showsCaption() const { return true; }   // false when the body already shows it

    static std::unique_ptr<PostBody> create(AppContext& ctx, const Post& post);

protected:
    Post* post() const { return ctx_.services.posts().find(postId_); }
    static void drawCard(const Rect& area);

    AppContext& ctx_;
    int postId_;
};
