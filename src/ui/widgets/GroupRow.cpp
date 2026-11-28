#include "ui/widgets/GroupRow.h"

#include "ui/ScreenFactory.h"
#include "ui/Style.h"

GroupRow::GroupRow(AppContext& ctx, int groupId)
    : ctx_(ctx), groupId_(groupId), button_("Join", [] {}, ButtonStyle::Primary) {
    Group* g = ctx.services.groups().find(groupId);
    bool member = g && g->isMember(ctx.me());
    button_.setLabel(member ? "Leave" : "Join").setStyle(member ? ButtonStyle::Secondary : ButtonStyle::Primary);
    button_ = Button(member ? "Leave" : "Join", [this] {
        GroupManager& gm = ctx_.services.groups();
        Group* grp = gm.find(groupId_);
        if (!grp) return;
        Result r = grp->isMember(ctx_.me()) ? gm.leave(groupId_, ctx_.me()) : gm.join(groupId_, ctx_.me());
        ctx_.nav.toast(r.message().empty() ? (r ? "Done." : "Not possible.") : r.message(), r ? ToastKind::Success : ToastKind::Error);
        ctx_.nav.refreshAll();
    }, member ? ButtonStyle::Secondary : ButtonStyle::Primary);
}

void GroupRow::update(InputState& in) {
    button_.setBounds(Rect{bounds_.right() - Style::kPad - 76, bounds_.cy() - 17, 76, 34});
    button_.update(in);
    if (in.clickIn(bounds_)) ScreenFactory::openGroup(ctx_, groupId_);
}

void GroupRow::draw() const {
    Group* g = ctx_.services.groups().find(groupId_);
    if (!g) return;
    Theme& t = Theme::instance();
    Gfx::line(bounds_.x + Style::kPad, bounds_.bottom() - 1, bounds_.right() - Style::kPad, bounds_.bottom() - 1, 1, t.border());
    float textW = bounds_.w - 2 * Style::kPad - 90;
    Gfx::text(Gfx::ellipsize(g->name(), Style::kFont, textW), bounds_.x + Style::kPad, bounds_.y + 12, Style::kFont, t.text(), true);
    std::string sub = (g->course().empty() ? std::string("No course") : g->course()) + "  -  " +
                      std::to_string(g->members().size()) + (g->members().size() == 1 ? " member" : " members");
    Gfx::text(Gfx::ellipsize(sub, Style::kFontSmall, textW), bounds_.x + Style::kPad, bounds_.y + 38, Style::kFontSmall, t.subtext());
    button_.draw();
}
