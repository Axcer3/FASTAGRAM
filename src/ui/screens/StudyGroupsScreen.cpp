#include "ui/screens/StudyGroupsScreen.h"

#include "ui/widgets/EmptyState.h"
#include "ui/widgets/GroupRow.h"
#include "ui/widgets/Label.h"

std::vector<BarAction> StudyGroupsScreen::barActions() {
    return {BarAction{Icon::Plus, [this] {
        ctx_.nav.prompt("Group name", "e.g. OOP revision", "", false, [this](const std::string& name) {
            ctx_.nav.prompt("Course", "e.g. CS1004", "", false, [this, name](const std::string& course) {
                Result r = ctx_.services.groups().create(name, course, ctx_.me());
                ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
                ctx_.nav.refreshAll();
            });
        });
    }, 0}};
}

void StudyGroupsScreen::refresh() {
    list_.clear();
    GroupManager& gm = ctx_.services.groups();
    auto mine = gm.forUser(ctx_.me());
    if (!mine.empty()) {
        list_.add(std::make_unique<Label>("My groups", LabelStyle::Heading));
        for (Group* g : mine) list_.add(std::make_unique<GroupRow>(ctx_, g->id()));
    }
    bool any = false;
    for (Group* g : gm.all()) {
        if (g->isMember(ctx_.me())) continue;
        if (!any) list_.add(std::make_unique<Label>("Discover", LabelStyle::Heading));
        any = true;
        list_.add(std::make_unique<GroupRow>(ctx_, g->id()));
    }
    if (mine.empty() && !any) list_.add(std::make_unique<EmptyState>("No groups yet. Tap + to start one.", Icon::User));
}

void StudyGroupsScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void StudyGroupsScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
