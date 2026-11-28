#include "ui/screens/BoardScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/PostCard.h"
#include "ui/widgets/UserRow.h"
#include "ui/widgets/WidgetRef.h"

BoardScreen::BoardScreen(AppContext& ctx)
    : Screen(ctx), tabs_({"Notices", "Events", "Lost & Found", "Societies", "Study groups"}, 0, [this](int i) {
          if (i == 4) {
              tabs_.select(tab_);  // "Study groups" opens its own screen; keep the current tab
              ScreenFactory::openStudyGroups(ctx_);
              return;
          }
          tab_ = i;
          markDirty();
      }) {}

void BoardScreen::refresh() {
    list_.clear();
    list_.add(std::make_unique<WidgetRef>(tabs_));
    Services& s = ctx_.services;
    int me = ctx_.me();
    if (tab_ == 3) {
        int n = 0;
        for (const auto& a : s.accounts().items())
            if (a->typeName() == "Society" && !s.follows().blockedEither(me, a->id())) {
                list_.add(std::make_unique<UserRow>(ctx_, a->id(), std::vector<RowAction>{UserRow::followAction(ctx_, a->id())}));
                ++n;
            }
        if (n == 0) list_.add(std::make_unique<EmptyState>("No societies have joined yet.", Icon::Board));
        return;
    }
    PostKind kind = tab_ == 0 ? PostKind::Notice : (tab_ == 1 ? PostKind::Event : PostKind::LostFound);
    auto posts = s.feed().board(kind, me);
    const char* hint = tab_ == 0 ? "Official notices from faculty and societies." :
                       (tab_ == 1 ? "Upcoming events first. Tap I'm going to join." : "Lost something? Found something? Post it from the + tab.");
    list_.add(std::make_unique<Label>(hint, LabelStyle::Subtle));
    if (posts.empty()) list_.add(std::make_unique<EmptyState>("Nothing here yet.", Icon::Board));
    for (Post* p : posts) list_.add(std::make_unique<PostCard>(ctx_, p->id(), PostCard::Mode::Feed));
}

void BoardScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void BoardScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
