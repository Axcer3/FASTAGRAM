#include "ui/bodies/PollBody.h"

#include "models/PollPost.h"
#include "ui/Gfx.h"
#include "ui/Style.h"

namespace {
constexpr float kRowH = 40, kRowGap = 8, kQSize = 19;
}

float PollBody::questionHeight(float width) const {
    Post* p = post();
    if (!p) return 0;
    return static_cast<float>(Gfx::wrap(p->caption(), kQSize, width - 2 * Style::kPad).size()) * Gfx::lineHeight(kQSize);
}

float PollBody::height(float width) const {
    auto* poll = dynamic_cast<PollPost*>(post());
    if (!poll) return 0;
    float n = static_cast<float>(poll->options().size());
    return 18 + questionHeight(width) + 12 + n * (kRowH + kRowGap) + 24;
}

Rect PollBody::optionRect(const Rect& area, int i) const {
    float y = area.y + 18 + questionHeight(area.w) + 12 + static_cast<float>(i) * (kRowH + kRowGap);
    return Rect{area.x + Style::kPad, y, area.w - 2 * Style::kPad, kRowH};
}

bool PollBody::update(InputState& in, const Rect& area) {
    auto* poll = dynamic_cast<PollPost*>(post());
    if (!poll) return false;
    for (int i = 0; i < static_cast<int>(poll->options().size()); ++i) {
        if (in.clickIn(optionRect(area, i))) {
            Result r = ctx_.services.posts().vote(postId_, ctx_.me(), i);
            if (!r) ctx_.nav.toast(r.message(), ToastKind::Error);
            return true;
        }
    }
    return false;
}

void PollBody::draw(const Rect& area) const {
    auto* poll = dynamic_cast<PollPost*>(post());
    if (!poll) return;
    Theme& t = Theme::instance();
    drawCard(area);
    float y = area.y + 18;
    for (const auto& line : Gfx::wrap(poll->caption(), kQSize, area.w - 2 * Style::kPad)) {
        Gfx::text(line, area.x + Style::kPad, y, kQSize, t.text(), true);
        y += Gfx::lineHeight(kQSize);
    }
    int mine = poll->choiceOf(ctx_.me());
    int total = poll->totalVotes();
    for (int i = 0; i < static_cast<int>(poll->options().size()); ++i) {
        Rect r = optionRect(area, i);
        Gfx::fillRound(r, 8, t.surface());
        if (mine >= 0 && total > 0) {
            float share = static_cast<float>(poll->votesFor(i)) / static_cast<float>(total);
            Gfx::fillRound(Rect{r.x, r.y, std::max(16.f, r.w * share), r.h}, 8,
                           Theme::withAlpha(t.accent(), i == mine ? 150 : 70));
            Gfx::textIn(Rect{r.x, r.y, r.w - 12, r.h}, std::to_string(static_cast<int>(share * 100 + 0.5f)) + "%",
                        Style::kFontSmall + 1, t.text(), Align::Right, true);
        }
        Gfx::outlineRound(r, 8, i == mine ? 2.f : 1.f, i == mine ? t.accent() : t.border());
        Gfx::textIn(Rect{r.x + 12, r.y, r.w - 70, r.h}, poll->options()[static_cast<std::size_t>(i)], Style::kFont, t.text());
    }
    std::string foot = std::to_string(total) + (total == 1 ? " vote" : " votes");
    Gfx::text(mine >= 0 ? foot : foot + " - tap an option to vote", area.x + Style::kPad, area.bottom() - 22,
              Style::kFontSmall, t.subtext());
}
