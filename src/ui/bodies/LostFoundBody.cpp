#include "ui/bodies/LostFoundBody.h"

#include "models/LostFoundPost.h"
#include "ui/Gfx.h"
#include "ui/Style.h"
#include "ui/widgets/RichText.h"

float LostFoundBody::height(float width) const {
    Post* p = post();
    if (!p) return 0;
    float h = 20 + 30 + 28 + RichText::height(p->caption(), width - 2 * Style::kPad, Style::kFont) + 16;
    if (canClaim(p)) h += 50;
    return h;
}

Rect LostFoundBody::resolveRect(const Rect& area) const { return Rect{area.x + Style::kPad, area.bottom() - 50, 170, 38}; }

bool LostFoundBody::canClaim(const Post* p) const {
    auto* lf = dynamic_cast<const LostFoundPost*>(p);
    return lf && lf->isOpen() && lf->authorId() == ctx_.me();   // only the original poster, only while Open
}

bool LostFoundBody::update(InputState& in, const Rect& area) {
    Post* p = post();
    if (!canClaim(p)) return false;
    if (in.clickIn(resolveRect(area))) {
        Result r = ctx_.services.posts().claim(postId_, ctx_.me());
        ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
        return true;
    }
    return false;
}

void LostFoundBody::draw(const Rect& area) const {
    auto* lf = dynamic_cast<LostFoundPost*>(post());
    if (!lf) return;
    Theme& t = Theme::instance();
    drawCard(area);
    Rgba tag = lf->isClaimed() ? t.success() : (lf->isLost() ? t.danger() : t.accent());
    std::string label = lf->kindName();
    float w = Gfx::textWidth(label, Style::kFont) + 24;
    Gfx::fillRound(Rect{area.x + Style::kPad, area.y + 16, w, 28}, 14, tag);
    Gfx::textIn(Rect{area.x + Style::kPad, area.y + 16, w, 28}, label, Style::kFont, Rgba{255, 255, 255, 255}, Align::Center, true);
    Gfx::text(lf->item(), area.x + Style::kPad, area.y + 52, Style::kFontLarge, t.text(), true);
    Gfx::text("Place: " + lf->location(), area.x + Style::kPad, area.y + 80, Style::kFont, t.subtext());
    RichText::draw(lf->caption(), area.x + Style::kPad, area.y + 108, area.w - 2 * Style::kPad, Style::kFont, t.text(), t.accent());
    if (canClaim(lf)) {
        Rect r = resolveRect(area);
        Gfx::fillRound(r, 10, t.surface());
        Gfx::outlineRound(r, 10, 1.5f, t.accent());
        Gfx::textIn(r, "Mark as claimed", Style::kFont, t.accent(), Align::Center, true);
    }
}
