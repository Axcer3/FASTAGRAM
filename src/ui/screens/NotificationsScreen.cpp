#include "ui/screens/NotificationsScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/NotificationRow.h"
#include "ui/widgets/Spacer.h"

std::vector<BarAction> NotificationsScreen::barActions() {
    return {BarAction{Icon::Check, [this] {
        ctx_.services.notifications().markAllRead(ctx_.me());
        ctx_.nav.toast("All notifications marked as read", ToastKind::Success);
        ctx_.nav.refreshAll();
    }, 0}};
}

void NotificationsScreen::refresh() {
    list_.clear();
    auto notes = ctx_.services.notifications().forUser(ctx_.me());
    if (notes.empty()) {
        list_.add(std::make_unique<EmptyState>("No notifications yet. Likes, comments and follows show up here.", Icon::Bell));
    } else {
        int unread = ctx_.services.notifications().unreadCount(ctx_.me());
        if (unread > 0 && !ctx_.calm())
            list_.add(std::make_unique<Label>(std::to_string(unread) + " unread", LabelStyle::Subtle));
        for (auto* n : notes) list_.add(std::make_unique<NotificationRow>(ctx_, n->id()));
    }
    list_.add(std::make_unique<Spacer>(8));
    list_.add(std::make_unique<Button>("View my activity log", [this] { ScreenFactory::openActivityLog(ctx_); },
                                       ButtonStyle::Secondary), Style::kPad);
    list_.add(std::make_unique<Spacer>(20));
}

void NotificationsScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void NotificationsScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
