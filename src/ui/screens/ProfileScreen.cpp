#include "ui/screens/ProfileScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/UserActions.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/HighlightRow.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/PostCard.h"
#include "ui/widgets/PostGridRow.h"
#include "ui/widgets/ProfileHeader.h"
#include "ui/widgets/Spacer.h"

ProfileScreen::ProfileScreen(AppContext& ctx, int userId) : Screen(ctx), userId_(userId) {}

std::string ProfileScreen::title() const {
    Account* a = ctx_.services.users().byId(target());
    return a ? "@" + a->username() : "Profile";
}

std::vector<BarAction> ProfileScreen::barActions() {
    if (target() == ctx_.me()) return {BarAction{Icon::Gear, [this] { ScreenFactory::openSettings(ctx_); }, 0}};
    int id = target();
    return {BarAction{Icon::Dots, [this, id] { UserActions::menu(ctx_, id); }, 0}};
}

void ProfileScreen::refresh() {
    list_.clear();
    Services& s = ctx_.services;
    int id = target();
    Account* a = s.users().byId(id);
    if (!a) {
        if (userId_ != 0) ctx_.nav.pop();  // the account was deleted while this page was open
        return;
    }
    int me = ctx_.me();
    if (id != me && s.follows().blockedEither(me, id) && !s.follows().isBlocked(me, id)) {
        ctx_.nav.pop();
        return;
    }
    list_.add(std::make_unique<ProfileHeader>(ctx_, id));
    if (!s.feed().canViewProfile(*a, me)) {
        list_.add(std::make_unique<EmptyState>("This account is private. Follow it to see its posts and stories.", Icon::Lock));
        return;
    }
    auto highlights = std::make_unique<HighlightRow>(ctx_, id);
    if (!highlights->empty()) list_.add(std::move(highlights));

    auto posts = s.feed().profile(id, me);
    if (a->typeName() == "Society" || a->typeName() == "Faculty") {
        int shown = 0;
        for (Post* p : posts)
            if ((p->kind() == PostKind::Notice || p->kind() == PostKind::Event) && shown < 3) {
                if (shown == 0) list_.add(std::make_unique<Label>("Notices and events", LabelStyle::Heading));
                list_.add(std::make_unique<PostCard>(ctx_, p->id(), PostCard::Mode::Feed));
                ++shown;
            }
    }
    if (posts.empty()) {
        list_.add(std::make_unique<EmptyState>(id == me ? "You have not posted yet. Tap + to share something." : "No posts yet.", Icon::Image));
    } else {
        list_.add(std::make_unique<Spacer>(2));
        std::vector<int> row;
        for (Post* p : posts) {
            row.push_back(p->id());
            if (row.size() == 3) {
                list_.add(std::make_unique<PostGridRow>(ctx_, row));
                row.clear();
            }
        }
        if (!row.empty()) list_.add(std::make_unique<PostGridRow>(ctx_, row));
    }
    list_.add(std::make_unique<Spacer>(20));
}

void ProfileScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void ProfileScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
