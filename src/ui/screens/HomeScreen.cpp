#include "ui/screens/HomeScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/PostCard.h"
#include "ui/widgets/StoryRow.h"
#include "ui/widgets/WidgetRef.h"

HomeScreen::HomeScreen(AppContext& ctx)
    : Screen(ctx), sort_({"Newest", "Most liked", "Oldest"}, 0, [this](int i) {
          mode_ = i == 1 ? SortMode::MostLiked : (i == 2 ? SortMode::Oldest : SortMode::Newest);
          shown_ = pageSize();
          markDirty();
      }) {}

std::vector<BarAction> HomeScreen::barActions() {
    int unread = ctx_.calm() ? 0 : ctx_.services.messages().unreadCount(ctx_.me());
    return {BarAction{Icon::Send, [this] { ScreenFactory::openChatList(ctx_); }, unread},
            BarAction{Icon::Board, [this] { ScreenFactory::openBoard(ctx_); }, 0}};
}

void HomeScreen::refresh() {
    list_.clear();
    if (!ctx_.calm()) list_.add(std::make_unique<StoryRow>(ctx_));
    list_.add(std::make_unique<WidgetRef>(sort_));
    auto posts = ctx_.services.feed().home(ctx_.me(), mode_);
    if (posts.empty()) {
        list_.add(std::make_unique<EmptyState>("Your feed is empty. Follow people, or share your first post with the + tab.", Icon::Image));
        return;
    }
    int limit = std::min(shown_, static_cast<int>(posts.size()));
    for (int i = 0; i < limit; ++i)
        list_.add(std::make_unique<PostCard>(ctx_, posts[static_cast<std::size_t>(i)]->id(), PostCard::Mode::Feed));
    if (limit < static_cast<int>(posts.size())) {
        list_.add(std::make_unique<Button>("Load more", [this] {
            shown_ += pageSize();
            markDirty();
        }, ButtonStyle::Secondary), Style::kPad);
    } else {
        list_.add(std::make_unique<Label>(ctx_.calm() ? "That's enough for now. Take a break." : "You're all caught up.",
                                          LabelStyle::Subtle, Align::Center));
    }
    list_.add(std::make_unique<Label>("", LabelStyle::Subtle));
}

void HomeScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void HomeScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
