#include "ui/PostActions.h"

#include "ui/ScreenFactory.h"

void PostActions::toastResult(AppContext& ctx, const Result& r) {
    if (!r.message().empty()) ctx.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
    ctx.nav.refreshAll();
}

void PostActions::menu(AppContext& ctx, int postId) {
    Post* p = ctx.services.posts().find(postId);
    if (!p) return;
    Services& s = ctx.services;
    int me = ctx.me();
    std::vector<MenuItem> items;
    Account* meAcc = ctx.meAccount();
    bool mine = p->authorId() == me;
    bool canEdit = meAcc && meAcc->canEditPost(p->authorId());
    bool canDelete = meAcc && meAcc->canDeletePost(p->authorId());   // an Admin may delete anyone's post
    bool saved = ctx.meAccount() && ctx.meAccount()->isSaved(postId);

    items.push_back({saved ? "Remove from saved" : "Save", false, [&ctx, postId] { toggleSave(ctx, postId); }});
    if (!saved) items.push_back({"Save to collection...", false, [&ctx, postId] { saveToCollection(ctx, postId); }});
    items.push_back({"Share in a message", false, [&ctx, postId] { share(ctx, postId); }});
    if (canEdit || mine) {
        if (p->draft())
            items.insert(items.begin(), {"Publish now", false, [&ctx, postId] {
                toastResult(ctx, ctx.services.posts().publishDraft(postId, ctx.me()));
            }});
        items.push_back({"Edit caption", false, [&ctx, postId] {
            Post* q = ctx.services.posts().find(postId);
            if (!q) return;
            ctx.nav.prompt("Edit caption", "Caption", q->caption(), false, [&ctx, postId](const std::string& text) {
                toastResult(ctx, ctx.services.posts().edit(postId, ctx.me(), text));
            });
        }});
        bool pinned = p->pinned(), archived = p->archived();
        items.push_back({pinned ? "Unpin from profile" : "Pin to profile", false, [&ctx, postId, pinned] {
            toastResult(ctx, ctx.services.posts().setPinned(postId, ctx.me(), !pinned));
        }});
        items.push_back({archived ? "Unarchive" : "Archive", false, [&ctx, postId, archived] {
            toastResult(ctx, ctx.services.posts().setArchived(postId, ctx.me(), !archived));
        }});
        if (canDelete) items.push_back({"Delete", true, [&ctx, postId] { confirmDelete(ctx, postId); }});
    } else {
        int author = p->authorId();
        items.push_back({"View profile", false, [&ctx, author] { ScreenFactory::openProfile(ctx, author); }});
        items.push_back({s.follows().isMuted(me, author) ? "Unmute author" : "Mute author", false, [&ctx, author] {
            toastResult(ctx, ctx.services.follows().setMuted(ctx.me(), author, !ctx.services.follows().isMuted(ctx.me(), author)));
        }});
        items.push_back({"Report post", true, [&ctx, postId] { report(ctx, postId); }});
        if (canDelete) items.push_back({"Delete post (admin)", true, [&ctx, postId] { confirmDelete(ctx, postId); }});
    }
    ctx.nav.menu("Post options", std::move(items));
}

void PostActions::share(AppContext& ctx, int postId) {
    ScreenFactory::pickPerson(ctx, "Send to...", [&ctx, postId](int userId) {
        toastResult(ctx, ctx.services.messages().sendShare(ctx.me(), userId, postId, ""));
    });
}

void PostActions::report(AppContext& ctx, int postId) {
    std::vector<MenuItem> items;
    for (const char* reason : {"Spam", "Inappropriate content", "Harassment", "False information"}) {
        std::string r = reason;
        items.push_back({r, false, [&ctx, postId, r] { toastResult(ctx, ctx.services.posts().report(postId, ctx.me(), r)); }});
    }
    ctx.nav.menu("Why are you reporting this?", std::move(items));
}

void PostActions::saveToCollection(AppContext& ctx, int postId) {
    ctx.nav.prompt("Collection name", "e.g. Study material", "", false, [&ctx, postId](const std::string& name) {
        toastResult(ctx, ctx.services.posts().toggleSave(postId, ctx.me(), name));
    });
}

void PostActions::toggleSave(AppContext& ctx, int postId) {
    toastResult(ctx, ctx.services.posts().toggleSave(postId, ctx.me()));
}

void PostActions::confirmDelete(AppContext& ctx, int postId) {
    ctx.nav.confirm("Delete post?", "Its comments, likes and notifications will be removed too.", "Delete", true, [&ctx, postId] {
        Result r = ctx.services.posts().remove(postId, ctx.me());
        if (!r) return toastResult(ctx, r);
        ctx.nav.refreshAll();
        ctx.nav.confirm("Post deleted", "You can bring it back for a few seconds.", "Undo", false, [&ctx] {
            toastResult(ctx, ctx.services.posts().undoDelete(ctx.me()));
        });
    });
}
