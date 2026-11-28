#include "ui/screens/TagFeedScreen.h"

#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/PostGridRow.h"

void TagFeedScreen::refresh() {
    list_.clear();
    auto posts = ctx_.services.feed().byTag(tag_, ctx_.me());
    list_.add(std::make_unique<Label>(std::to_string(posts.size()) + (posts.size() == 1 ? " post" : " posts"), LabelStyle::Subtle));
    if (posts.empty()) list_.add(std::make_unique<EmptyState>("No posts use this tag yet.", Icon::Search));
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

void TagFeedScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void TagFeedScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
