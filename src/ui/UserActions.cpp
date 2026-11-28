#include "ui/UserActions.h"
#include "ui/ScreenFactory.h"
using namespace std;

void UserActions::toastResult(AppContext& ctx, const Result& r) {
    if (!r.message().empty())
        ctx.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
    ctx.nav.refreshAll();
}

void UserActions::menu(AppContext& ctx, int userId) {
    Services& s = ctx.services;
    int me = ctx.me();
    if (userId == me || !s.users().byId(userId)) return;

    vector<MenuItem> items;
    items.push_back({"Send message", false, [&ctx, userId] { ScreenFactory::openChat(ctx, userId); }});

    bool muted = s.follows().isMuted(me, userId);
    items.push_back({muted ? "Unmute" : "Mute (hide posts and stories)", false, [&ctx, userId, muted] {
        toastResult(ctx, ctx.services.follows().setMuted(ctx.me(), userId, !muted));
    }});

    bool restricted = s.follows().isRestricted(me, userId);
    items.push_back({restricted ? "Remove restriction" : "Restrict", false, [&ctx, userId, restricted] {
        toastResult(ctx, ctx.services.follows().setRestricted(ctx.me(), userId, !restricted));
    }});

    items.push_back({"Report account", true, [&ctx, userId] {
        toastResult(ctx, ctx.services.reports().report(ctx.me(), "account", userId, "reported from profile"));
    }});

    if (s.follows().isBlocked(me, userId)) {
        items.push_back({"Unblock", false, [&ctx, userId] {
            toastResult(ctx, ctx.services.follows().unblock(ctx.me(), userId));
        }});
    } else {
        items.push_back({"Block", true, [&ctx, userId] {
            ctx.nav.confirm("Block this account?", "They will no longer see your posts or be able to message you.", "Block", true,
                            [&ctx, userId] { toastResult(ctx, ctx.services.follows().block(ctx.me(), userId)); });
        }});
    }

    ctx.nav.menu(s.users().handleOf(userId), move(items));
}   