#include "ui/screens/StoryViewerScreen.h"

#include "ui/Style.h"

namespace {
constexpr float kStorySeconds = 5.f, kControls = 66;
}

StoryViewerScreen::StoryViewerScreen(AppContext& ctx, int authorId, bool highlights, std::string highlightTitle)
    : Screen(ctx),
      authorId_(authorId),
      highlights_(highlights),
      title_(std::move(highlightTitle)),
      reply_("Send a reply..."),
      send_("Send", [this] { sendReply(); }),
      seen_("Seen by", [this] {
          Story* s = current();
          if (!s) return;
          std::vector<MenuItem> items;
          for (int v : s->viewers()) items.push_back({ctx_.services.users().nameOf(v) + "  " + ctx_.services.users().handleOf(v), false, {}});
          if (items.empty()) return ctx_.nav.toast("Nobody has seen this story yet.");
          ctx_.nav.menu("Seen by " + std::to_string(items.size()), std::move(items));
      }, ButtonStyle::Secondary),
      keep_("Highlight", [this] {
          Story* s = current();
          if (!s) return;
          int id = s->id();
          ctx_.nav.prompt("Add to highlight", "Highlight name", s->highlightTitle(), false, [this, id](const std::string& name) {
              Result r = ctx_.services.stories().addToHighlight(id, ctx_.me(), name);
              ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
              ctx_.nav.refreshAll();
          });
      }, ButtonStyle::Secondary),
      delete_("Delete", [this] {
          Story* s = current();
          if (!s) return;
          int id = s->id();
          ctx_.nav.confirm("Delete story?", "This cannot be undone.", "Delete", true, [this, id] {
              Result r = ctx_.services.stories().remove(id, ctx_.me());
              ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
              ctx_.nav.refreshAll();
              ctx_.nav.pop();
          });
      }, ButtonStyle::Danger) {
    reply_.setMaxLength(200);
    reply_.setOnSubmit([this] { sendReply(); });
}

Story* StoryViewerScreen::current() const {
    if (index_ < 0 || index_ >= static_cast<int>(ids_.size())) return nullptr;
    return ctx_.services.storyRepo().find(ids_[static_cast<std::size_t>(index_)]);
}

void StoryViewerScreen::refresh() {
    if (loaded_) return;  // the list of stories is fixed once the viewer opens
    loaded_ = true;
    StoryManager& sm = ctx_.services.stories();
    if (highlights_) {
        for (Story* s : sm.highlightsOf(authorId_, ctx_.me()))
            if (title_.empty() || s->highlightTitle() == title_) ids_.push_back(s->id());
    } else {
        for (Story* s : sm.activeBy(authorId_, ctx_.me())) ids_.push_back(s->id());
    }
    if (ids_.empty()) {
        ctx_.nav.pop();
        return;
    }
    // start at the first story that has not been seen yet
    for (std::size_t i = 0; i < ids_.size(); ++i) {
        Story* s = ctx_.services.storyRepo().find(ids_[i]);
        if (s && !s->seenBy(ctx_.me()) && authorId_ != ctx_.me()) {
            index_ = static_cast<int>(i);
            break;
        }
    }
    show(index_);
}

void StoryViewerScreen::show(int index) {
    index_ = index;
    elapsed_ = 0;
    if (Story* s = current()) ctx_.services.stories().markViewed(s->id(), ctx_.me());
}

void StoryViewerScreen::advance() {
    if (index_ + 1 < static_cast<int>(ids_.size())) show(index_ + 1);
    else ctx_.nav.pop();
}

void StoryViewerScreen::sendReply() {
    Story* s = current();
    if (!s) return;
    Result r = ctx_.services.stories().reply(s->id(), ctx_.me(), reply_.text());
    ctx_.nav.toast(r ? "Reply sent" : r.message(), r ? ToastKind::Success : ToastKind::Error);
    if (r) reply_.clear();
}

Rect StoryViewerScreen::controlsRect() const { return Rect{area_.x, area_.bottom() - kControls, area_.w, kControls}; }

void StoryViewerScreen::update(InputState& in) {
    if (!current()) return;
    bool own = authorId_ == ctx_.me();
    Rect c = controlsRect();
    Rect closeR{area_.right() - 52, area_.y + 22, 44, 44};

    if (own) {
        float w = (c.w - 2 * Style::kPad - 16) / 3;
        seen_.setLabel("Seen by " + std::to_string(current()->viewers().size()));
        seen_.setBounds(Rect{c.x + Style::kPad, c.y + 12, w, 42});
        keep_.setBounds(Rect{c.x + Style::kPad + w + 8, c.y + 12, w, 42});
        delete_.setBounds(Rect{c.x + Style::kPad + 2 * (w + 8), c.y + 12, w, 42});
        seen_.update(in);
        keep_.update(in);
        delete_.update(in);
    } else {
        reply_.setBounds(Rect{c.x + Style::kPad, c.y + 11, c.w - 2 * Style::kPad - 76, 44});
        send_.setBounds(Rect{c.right() - Style::kPad - 68, c.y + 11, 68, 44});
        reply_.update(in);
        send_.update(in);
    }
    if (in.clickIn(closeR)) return ctx_.nav.pop();

    Rect media{area_.x, area_.y + 80, area_.w, area_.h - 80 - kControls};
    if (in.clickIn(Rect{media.x, media.y, media.w * 0.3f, media.h})) {
        if (index_ > 0) show(index_ - 1);
        else elapsed_ = 0;
        return;
    }
    if (in.clickIn(media)) return advance();

    bool paused = reply_.focused() || in.down;
    if (!paused) elapsed_ += Gfx::dt();
    if (elapsed_ >= kStorySeconds) advance();
}

void StoryViewerScreen::draw() const {
    Story* s = current();
    Theme& t = Theme::instance();
    Gfx::fillRect(area_, Rgba{0, 0, 0, 255});
    if (!s) return;
    Gfx::picture(s->image(), Rect{area_.x, area_.y, area_.w, area_.h});
    Gfx::fillRect(Rect{area_.x, area_.y, area_.w, 92}, Rgba{0, 0, 0, 110});
    Gfx::fillRect(Rect{area_.x, area_.bottom() - 150, area_.w, 150}, Rgba{0, 0, 0, 110});

    int n = static_cast<int>(ids_.size());
    float segW = (area_.w - 2 * Style::kPad - static_cast<float>(n - 1) * 4) / static_cast<float>(n);
    for (int i = 0; i < n; ++i) {
        Rect r{area_.x + Style::kPad + static_cast<float>(i) * (segW + 4), area_.y + 12, segW, 3};
        Gfx::fillRound(r, 1.5f, Rgba{255, 255, 255, 90});
        float fill = i < index_ ? 1.f : (i == index_ ? std::min(1.f, elapsed_ / kStorySeconds) : 0.f);
        if (fill > 0) Gfx::fillRound(Rect{r.x, r.y, r.w * fill, r.h}, 1.5f, Rgba{255, 255, 255, 255});
    }
    Account* a = ctx_.services.users().byId(s->authorId());
    Gfx::avatar(area_.x + Style::kPad + 18, area_.y + 44, 18, a ? a->avatarSeed() : 0, a ? a->displayName() : "?");
    Gfx::text(a ? a->displayName() : "[deleted]", area_.x + Style::kPad + 44, area_.y + 30, Style::kFont, Rgba{255, 255, 255, 255}, true);
    Gfx::text(s->isHighlight() ? "Highlight: " + s->highlightTitle() : s->createdAt().label(), area_.x + Style::kPad + 44,
              area_.y + 50, Style::kFontSmall, Rgba{230, 230, 235, 255});
    Gfx::icon(Icon::Close, Rect{area_.right() - 44, area_.y + 28, 28, 28}, Rgba{255, 255, 255, 255}, 2.4f);

    if (!s->caption().empty()) {
        float y = area_.bottom() - kControls - 14;
        auto lines = Gfx::wrap(s->caption(), Style::kFontLarge, area_.w - 2 * Style::kPad);
        y -= static_cast<float>(lines.size()) * Gfx::lineHeight(Style::kFontLarge);
        for (const auto& line : lines) {
            Gfx::textIn(Rect{area_.x + Style::kPad, y, area_.w - 2 * Style::kPad, Gfx::lineHeight(Style::kFontLarge)}, line,
                        Style::kFontLarge, Rgba{255, 255, 255, 255}, Align::Center, true);
            y += Gfx::lineHeight(Style::kFontLarge);
        }
    }
    Gfx::fillRect(controlsRect(), Rgba{t.surface().r, t.surface().g, t.surface().b, 235});
    if (authorId_ == ctx_.me()) {
        seen_.draw();
        keep_.draw();
        delete_.draw();
    } else {
        reply_.draw();
        send_.draw();
    }
}
