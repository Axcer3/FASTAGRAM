#include "ui/screens/PeopleListScreen.h"

#include <algorithm>

#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/UserRow.h"
#include "ui/widgets/WidgetRef.h"

PeopleListScreen::PeopleListScreen(AppContext& ctx, Mode mode, int userId, std::string title, std::function<void(int)> onPick)
    : Screen(ctx), mode_(mode), userId_(userId), title_(std::move(title)), onPick_(std::move(onPick)), search_("Search by name or @username") {
    search_.setMaxLength(40);
    if (mode_ == Mode::Pick) search_.requestFocus();
}

std::string PeopleListScreen::title() const {
    if (!title_.empty()) return title_;
    switch (mode_) {
        case Mode::Followers: return "Followers";
        case Mode::Following: return "Following";
        case Mode::Requests: return "Follow requests";
        case Mode::Blocked: return "Blocked accounts";
        case Mode::Pick: return "Choose a person";
    }
    return "People";
}

void PeopleListScreen::refresh() {
    list_.clear();
    Services& s = ctx_.services;
    int me = ctx_.me();
    std::vector<int> ids;
    std::string empty = "Nobody here yet.";

    switch (mode_) {
        case Mode::Followers:
        case Mode::Following: {
            Account* owner = s.users().byId(userId_);
            if (!owner) { ctx_.nav.pop(); return; }
            if (!s.feed().canViewProfile(*owner, me)) {
                list_.add(std::make_unique<EmptyState>("This account is private.", Icon::Lock));
                return;
            }
            ids = mode_ == Mode::Followers ? s.follows().followers(userId_) : s.follows().following(userId_);
            ids.erase(std::remove_if(ids.begin(), ids.end(), [&](int id) { return id != me && s.follows().blockedEither(me, id); }), ids.end());
            break;
        }
        case Mode::Requests: ids = s.follows().requestsFor(me); empty = "No pending follow requests."; break;
        case Mode::Blocked: ids = s.follows().blockedBy(me); empty = "You have not blocked anyone."; break;
        case Mode::Pick: {
            list_.add(std::make_unique<WidgetRef>(search_), Style::kPad);
            std::string q = search_.text();
            std::vector<Account*> found = q.empty() ? s.users().suggestions(me, 12) : s.users().search(q, me);
            if (q.empty()) {
                for (int id : s.follows().following(me))
                    if (std::find_if(found.begin(), found.end(), [id](Account* a) { return a->id() == id; }) == found.end())
                        if (Account* a = s.users().byId(id)) found.push_back(a);
                list_.add(std::make_unique<Label>("Suggestions", LabelStyle::Heading));
            }
            for (Account* a : found) {
                if (a->id() == me || s.follows().blockedEither(me, a->id())) continue;
                int id = a->id();
                list_.add(std::make_unique<UserRow>(ctx_, id, std::vector<RowAction>{}, [this, id] {
                    auto cb = onPick_;
                    ctx_.nav.pop();
                    if (cb) cb(id);
                }));
            }
            if (list_.count() <= 1) list_.add(std::make_unique<EmptyState>("No matching people.", Icon::User));
            lastQuery_ = q;
            return;
        }
    }
    for (int id : ids) {
        if (!s.users().byId(id)) continue;
        std::vector<RowAction> actions;
        if (mode_ == Mode::Requests) {
            actions.push_back(RowAction{"Accept", ButtonStyle::Primary, [this, id] {
                Result r = ctx_.services.follows().accept(ctx_.me(), id);
                ctx_.nav.toast(r ? "Request accepted." : r.message(), r ? ToastKind::Success : ToastKind::Error);
                ctx_.nav.refreshAll();
            }});
            actions.push_back(RowAction{"Decline", ButtonStyle::Secondary, [this, id] {
                ctx_.services.follows().decline(ctx_.me(), id);
                ctx_.nav.refreshAll();
            }});
        } else if (mode_ == Mode::Blocked) {
            actions.push_back(RowAction{"Unblock", ButtonStyle::Secondary, [this, id] {
                Result r = ctx_.services.follows().unblock(ctx_.me(), id);
                ctx_.nav.toast(r.message().empty() ? "Unblocked." : r.message(), ToastKind::Success);
                ctx_.nav.refreshAll();
            }});
        } else {
            actions.push_back(UserRow::followAction(ctx_, id));
        }
        list_.add(std::make_unique<UserRow>(ctx_, id, std::move(actions)));
    }
    if (ids.empty()) list_.add(std::make_unique<EmptyState>(empty, Icon::User));
}

void PeopleListScreen::update(InputState& in) {
    if (mode_ == Mode::Pick && search_.text() != lastQuery_) markDirty();
    list_.setBounds(area_);
    list_.update(in);
}

void PeopleListScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
