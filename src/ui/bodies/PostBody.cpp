#include "ui/bodies/PostBody.h"

#include "ui/Gfx.h"
#include "ui/bodies/CapsuleBody.h"
#include "ui/bodies/EventBody.h"
#include "ui/bodies/LostFoundBody.h"
#include "ui/bodies/NoticeBody.h"
#include "ui/bodies/PhotoBody.h"
#include "ui/bodies/PollBody.h"
#include "ui/bodies/TextBody.h"

void PostBody::drawCard(const Rect& area) { Gfx::fillRect(area, Theme::instance().surfaceAlt()); }

std::unique_ptr<PostBody> PostBody::create(AppContext& ctx, const Post& post) {
    int id = post.id();
    switch (post.kind()) {
        case PostKind::Photo:
        case PostKind::Carousel: return std::make_unique<PhotoBody>(ctx, id);
        case PostKind::Text: return std::make_unique<TextBody>(ctx, id);
        case PostKind::Poll: return std::make_unique<PollBody>(ctx, id);
        case PostKind::Notice: return std::make_unique<NoticeBody>(ctx, id);
        case PostKind::Event: return std::make_unique<EventBody>(ctx, id);
        case PostKind::LostFound: return std::make_unique<LostFoundBody>(ctx, id);
        case PostKind::TimeCapsule: return std::make_unique<CapsuleBody>(ctx, id);
    }
    return std::make_unique<PhotoBody>(ctx, id);
}
