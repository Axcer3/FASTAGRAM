#include "ui/widgets/MessageBubble.h"

#include <algorithm>

#include "ui/Gfx.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"

namespace {
constexpr float kSize = 15, kPadIn = 12;
}

MessageBubble::MessageBubble(AppContext& ctx, int messageId, bool showStatus)
    : ctx_(ctx), id_(messageId), showStatus_(showStatus) {}

std::string MessageBubble::contentOf(const Message& m) const {
    std::string s = m.text();
    if (m.sharedPostId() != 0) {
        Post* p = ctx_.services.posts().find(m.sharedPostId());
        s += p ? "\n> " + ctx_.services.users().nameOf(p->authorId()) + ": " + p->preview() : "\n> (post no longer available)";
    }
    return s;
}

MessageBubble::Geometry MessageBubble::geometry(const Rect& b, const Message& m) const {
    Geometry g;
    float maxW = b.w * 0.74f - 2 * kPadIn;
    g.lines = Gfx::wrap(contentOf(m), kSize, maxW);
    float widest = 0;
    for (const auto& l : g.lines) widest = std::max(widest, Gfx::textWidth(l, kSize));
    float w = widest + 2 * kPadIn;
    float h = static_cast<float>(g.lines.size()) * Gfx::lineHeight(kSize) + 2 * 9;
    bool mine = m.senderId() == ctx_.me();
    float x = mine ? b.right() - Style::kPad - w : b.x + Style::kPad;
    g.bubble = Rect{x, b.y + 4, w, h};
    g.height = h + 8 + (m.reaction().empty() ? 0.f : 10.f) + (showStatus_ ? 18.f : 0.f);
    return g;
}

float MessageBubble::preferredHeight(float width) const {
    Message* m = message();
    if (!m) return 0;
    return geometry(Rect{0, 0, width, 0}, *m).height;
}

void MessageBubble::update(InputState& in) {
    Message* m = message();
    if (!m || !in.clickIn(geometry(bounds_, *m).bubble)) return;
    int id = id_, me = ctx_.me(), shared = m->sharedPostId();
    std::vector<MenuItem> items;
    if (shared != 0 && ctx_.services.posts().find(shared))
        items.push_back({"Open shared post", false, [this, shared] { ScreenFactory::openPost(ctx_, shared); }});
    for (const char* r : {"+1", "<3", ":D", "!!", "ok"}) {
        std::string reaction = r;
        items.push_back({"React  " + reaction, false, [this, id, reaction] {
            ctx_.services.messages().react(id, ctx_.me(), reaction);
        }});
    }
    if (!m->reaction().empty())
        items.push_back({"Clear reaction", false, [this, id] { ctx_.services.messages().react(id, ctx_.me(), ""); }});
    if (m->senderId() == me)
        items.push_back({"Unsend", true, [this, id] {
            Result r = ctx_.services.messages().unsend(id, ctx_.me());
            ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
            ctx_.nav.refreshAll();
        }});
    ctx_.nav.menu("Message", std::move(items));
}

void MessageBubble::draw() const {
    Message* m = message();
    if (!m) return;
    Theme& t = Theme::instance();
    Geometry g = geometry(bounds_, *m);
    bool mine = m->senderId() == ctx_.me();
    Gfx::fillRound(g.bubble, 16, mine ? t.accent() : t.surfaceAlt());
    Rgba fg = mine ? t.accentText() : t.text();
    float y = g.bubble.y + 9;
    for (const auto& line : g.lines) {
        Gfx::text(line, g.bubble.x + kPadIn, y, kSize, fg);
        y += Gfx::lineHeight(kSize);
    }
    if (!m->reaction().empty()) {
        float w = Gfx::textWidth(m->reaction(), 12) + 14;
        float x = mine ? g.bubble.x : g.bubble.right() - w;
        Gfx::fillRound(Rect{x, g.bubble.bottom() - 6, w, 18}, 9, t.surface());
        Gfx::outlineRound(Rect{x, g.bubble.bottom() - 6, w, 18}, 9, 1, t.border());
        Gfx::textIn(Rect{x, g.bubble.bottom() - 6, w, 18}, m->reaction(), 12, t.text(), Align::Center, true);
    }
    if (showStatus_ && mine) {
        float sy = g.bubble.bottom() + (m->reaction().empty() ? 2.f : 12.f);
        Gfx::textIn(Rect{bounds_.x, sy, bounds_.w - Style::kPad, 16}, m->statusLabel() + "  " + m->sentAt().label(),
                    Style::kFontSmall - 1, t.subtext(), Align::Right);
    }
}
