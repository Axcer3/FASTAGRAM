#include "ui/screens/PostListScreen.h"

#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/PostCard.h"
#include "ui/widgets/PostGridRow.h"
#include "ui/widgets/WidgetRef.h"

PostListScreen::PostListScreen(AppContext& ctx, Mode mode)
    : Screen(ctx), mode_(mode), collections_({"All"}, 0, [this](int i) {
          current_ = i <= 0 || i >= static_cast<int>(names_.size()) ? "" : names_[static_cast<std::size_t>(i)];
          markDirty();
      }) {
    names_ = {"All"};
}

std::string PostListScreen::title() const {
    switch (mode_) {
        case Mode::Saved: return "Saved";
        case Mode::Archive: return "Archive";
        case Mode::Drafts: return "Drafts and scheduled";
    }
    return "";
}

void PostListScreen::refresh() {
    list_.clear();
    Services& s = ctx_.services;
    int me = ctx_.me();
    std::vector<Post*> posts;
    if (mode_ == Mode::Saved) {
        Account* a = ctx_.meAccount();
        names_ = {"All"};
        if (a) for (const auto& c : a->collections()) names_.push_back(c);
        collections_.setItems(names_);
        if (names_.size() > 1) list_.add(std::make_unique<WidgetRef>(collections_));
        for (Post* p : s.feed().saved(me))
            if (current_.empty() || (a && [&] { for (int id : a->savedPosts(current_)) if (id == p->id()) return true; return false; }()))
                posts.push_back(p);
    } else if (mode_ == Mode::Archive) {
        posts = s.feed().archived(me);
        list_.add(std::make_unique<Label>("Only you can see archived posts. Open one to bring it back.", LabelStyle::Subtle));
    } else {
        posts = s.feed().drafts(me);
        list_.add(std::make_unique<Label>("Open a draft and use the menu to publish it. Scheduled posts go live by themselves.", LabelStyle::Subtle));
    }

    if (posts.empty()) {
        list_.add(std::make_unique<EmptyState>(mode_ == Mode::Saved ? "Nothing saved yet. Tap the bookmark on a post." :
                                               (mode_ == Mode::Archive ? "No archived posts." : "No drafts or scheduled posts."), Icon::Bookmark));
        return;
    }
    if (mode_ == Mode::Drafts) {
        for (Post* p : posts) list_.add(std::make_unique<PostCard>(ctx_, p->id(), PostCard::Mode::Feed));
        return;
    }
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

void PostListScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void PostListScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
