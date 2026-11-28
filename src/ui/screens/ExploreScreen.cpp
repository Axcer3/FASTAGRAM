#include "ui/screens/ExploreScreen.h"

#include "core/TextUtil.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ChipGroup.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/PostGridRow.h"
#include "ui/widgets/Spacer.h"
#include "ui/widgets/UserRow.h"

ExploreScreen::ExploreScreen(AppContext& ctx) : Screen(ctx), search_("Search people, societies, #tags and posts") {
    search_.setMaxLength(60);
    search_.setOnSubmit([this] { remember(); });
}

void ExploreScreen::remember() {
    if (Account* me = ctx_.meAccount()) {
        me->addRecentSearch(search_.text());
        ctx_.services.accounts().save();
        markDirty();
    }
}

bool ExploreScreen::handleBack() {
    if (!search_.text().empty()) {  // Esc clears the search first
        search_.clear();
        return true;
    }
    return false;
}

void ExploreScreen::addGrid(const std::vector<Post*>& posts, std::size_t limit) {
    std::vector<int> row;
    for (std::size_t i = 0; i < posts.size() && i < limit; ++i) {
        row.push_back(posts[i]->id());
        if (row.size() == 3) {
            list_.add(std::make_unique<PostGridRow>(ctx_, row));
            row.clear();
        }
    }
    if (!row.empty()) list_.add(std::make_unique<PostGridRow>(ctx_, row));
}

void ExploreScreen::refresh() {
    list_.clear();
    Services& s = ctx_.services;
    int me = ctx_.me();
    std::string q = TextUtil::trim(query_);

    if (q.empty()) {
        Account* acc = ctx_.meAccount();
        if (acc && !acc->recentSearches().empty()) {
            std::vector<std::string> recents = acc->recentSearches();
            list_.add(std::make_unique<Label>("Recent searches", LabelStyle::Heading));
            list_.add(std::make_unique<ChipGroup>(recents, -1, [this, recents](int i) {
                search_.setText(recents[static_cast<std::size_t>(i)]);
            }));
            list_.add(std::make_unique<Button>("Clear history", [this] {
                if (Account* a = ctx_.meAccount()) a->clearRecentSearches();
                ctx_.services.accounts().save();
                markDirty();
            }, ButtonStyle::Text), Style::kPad);
        }
        auto people = s.users().suggestions(me, 4);
        if (!people.empty()) {
            list_.add(std::make_unique<Label>("Suggested for you", LabelStyle::Heading));
            for (Account* a : people) list_.add(std::make_unique<UserRow>(ctx_, a->id(), std::vector<RowAction>{UserRow::followAction(ctx_, a->id())}));
        }
        auto tags = s.index().topTags(8);
        if (!tags.empty()) {
            std::vector<std::string> names;
            for (const auto& t : tags) names.push_back("#" + t.first);
            list_.add(std::make_unique<Label>("Trending tags", LabelStyle::Heading));
            list_.add(std::make_unique<ChipGroup>(names, -1, [this, names](int i) { ScreenFactory::openTag(ctx_, names[static_cast<std::size_t>(i)]); }));
        }
        auto posts = s.feed().explore(me);
        list_.add(std::make_unique<Label>("Explore", LabelStyle::Heading));
        if (posts.empty()) list_.add(std::make_unique<EmptyState>("Nothing to explore yet.", Icon::Search));
        addGrid(posts, 30);
    } else {
        std::vector<Account*> persons, societies;
        if (q[0] != '#')
            for (Account* a : s.users().search(q, me)) (a->typeName() == "Society" ? societies : persons).push_back(a);
        auto tagHits = s.index().tagsStartingWith(q[0] == '#' ? q.substr(1) : q, 6);
        auto posts = s.feed().search(q, me);

        if (!persons.empty()) {
            list_.add(std::make_unique<Label>("People", LabelStyle::Heading));
            for (Account* a : persons) list_.add(std::make_unique<UserRow>(ctx_, a->id(), std::vector<RowAction>{UserRow::followAction(ctx_, a->id())}));
        }
        if (!societies.empty()) {
            list_.add(std::make_unique<Label>("Societies", LabelStyle::Heading));
            for (Account* a : societies) list_.add(std::make_unique<UserRow>(ctx_, a->id(), std::vector<RowAction>{UserRow::followAction(ctx_, a->id())}));
        }
        if (!tagHits.empty()) {
            std::vector<std::string> names;
            for (const auto& t : tagHits) names.push_back("#" + t);
            list_.add(std::make_unique<Label>("Tags", LabelStyle::Heading));
            list_.add(std::make_unique<ChipGroup>(names, -1, [this, names](int i) { ScreenFactory::openTag(ctx_, names[static_cast<std::size_t>(i)]); }));
        }
        if (!posts.empty()) {
            list_.add(std::make_unique<Label>("Posts", LabelStyle::Heading));
            addGrid(posts, 60);
        }
        if (persons.empty() && societies.empty() && tagHits.empty() && posts.empty())
            list_.add(std::make_unique<EmptyState>("No results for \"" + q + "\".", Icon::Search));
    }
    list_.add(std::make_unique<Spacer>(20));
}

void ExploreScreen::update(InputState& in) {
    search_.setBounds(Rect{area_.x + Style::kPad, area_.y + 8, area_.w - 2 * Style::kPad, Style::kFieldHeight});
    search_.update(in);
    if (search_.text() != query_) {
        query_ = search_.text();
        list_.scrollToTop();
        markDirty();
    }
    list_.setBounds(Rect{area_.x, area_.y + 60, area_.w, area_.h - 60});
    list_.update(in);
}

void ExploreScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
    Gfx::fillRect(Rect{area_.x, area_.y, area_.w, 60}, Theme::instance().background());
    search_.draw();
}
