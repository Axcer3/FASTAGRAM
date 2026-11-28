#include "ui/screens/ChatScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/UserActions.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/MessageBubble.h"
#include "ui/widgets/Spacer.h"

namespace {
constexpr float kInputBar = 64;
}

ChatScreen::ChatScreen(AppContext& ctx, int otherId)
    : Screen(ctx), otherId_(otherId), input_("Message..."), sendButton_("Send", [this] { send(); }) {
    input_.setMaxLength(500);
    input_.setOnSubmit([this] { send(); });
    input_.requestFocus();
}

std::string ChatScreen::title() const { return ctx_.services.users().nameOf(otherId_); }

std::vector<BarAction> ChatScreen::barActions() {
    Account* o = ctx_.services.users().byId(otherId_);
    if (!o || o->isBot()) return {};
    return {BarAction{Icon::Dots, [this] { UserActions::menu(ctx_, otherId_); }, 0}};
}

void ChatScreen::send() {
    Result r = ctx_.services.messages().sendText(ctx_.me(), otherId_, input_.text());
    if (!r) {
        ctx_.nav.toast(r.message(), ToastKind::Error);
        return;
    }
    input_.clear();
    input_.requestFocus();
    ctx_.nav.refreshAll();
}

void ChatScreen::refresh() {
    list_.clear();
    Services& s = ctx_.services;
    int me = ctx_.me();
    Account* other = s.users().byId(otherId_);
    if (!other || s.follows().blockedEither(me, otherId_)) {
        ctx_.nav.pop();
        return;
    }
    s.messages().markSeen(me, otherId_);

    if (other->isBot())
        list_.add(std::make_unique<Label>("FAST Buddy is a practice partner. Rehearse introductions and interview answers here.",
                                          LabelStyle::Subtle, Align::Center));
    if (s.messages().isRequest(me, otherId_)) {
        list_.add(std::make_unique<Label>(other->displayName() + " wants to message you. They can't see whether you read it until you accept.",
                                          LabelStyle::Subtle, Align::Center));
        list_.add(std::make_unique<Button>("Accept request", [this] {
            ctx_.services.messages().acceptRequest(ctx_.me(), otherId_);
            ctx_.nav.refreshAll();
        }), Style::kPad);
        list_.add(std::make_unique<Button>("Delete request", [this] {
            ctx_.services.messages().declineRequest(ctx_.me(), otherId_);
            ctx_.nav.refreshAll();
            ctx_.nav.pop();
        }, ButtonStyle::Secondary), Style::kPad);
        list_.add(std::make_unique<Spacer>(8));
    }
    auto thread = s.messages().thread(me, otherId_);
    int lastOwn = 0;
    for (auto* m : thread)
        if (m->senderId() == me) lastOwn = m->id();
    if (thread.empty()) list_.add(std::make_unique<EmptyState>("Say hello!", Icon::Chat));
    for (auto* m : thread) list_.add(std::make_unique<MessageBubble>(ctx_, m->id(), m->id() == lastOwn));
    list_.add(std::make_unique<Spacer>(8));
    if (thread.size() != lastCount_) {
        list_.scrollToBottom();
        lastCount_ = thread.size();
    }
}

void ChatScreen::update(InputState& in) {
    list_.setBounds(Rect{area_.x, area_.y, area_.w, area_.h - kInputBar});
    list_.update(in);
    input_.setBounds(Rect{area_.x + Style::kPad, area_.bottom() - kInputBar + 10, area_.w - 2 * Style::kPad - 76, Style::kFieldHeight});
    sendButton_.setBounds(Rect{area_.right() - Style::kPad - 68, area_.bottom() - kInputBar + 10, 68, Style::kFieldHeight});
    input_.update(in);
    sendButton_.update(in);
}

void ChatScreen::draw() const {
    Theme& t = Theme::instance();
    Gfx::fillRect(area_, t.background());
    list_.draw();
    Rect bar{area_.x, area_.bottom() - kInputBar, area_.w, kInputBar};
    Gfx::fillRect(bar, t.surface());
    Gfx::line(bar.x, bar.y, bar.right(), bar.y, 1, t.border());
    input_.draw();
    sendButton_.draw();
}
