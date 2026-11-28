#pragma once
#include "ui/Screen.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/TextField.h"

// Explore tab (F2, Q1-Q4): a search box; when empty it shows recent searches, suggested people,
// trending tags and the explore grid; while typing it shows people, societies, tags and posts.
class ExploreScreen : public Screen {
public:
    explicit ExploreScreen(AppContext& ctx);

    std::string title() const override { return "Explore"; }
    bool handleBack() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    void addGrid(const std::vector<Post*>& posts, std::size_t limit);
    void remember();

    TextField search_;
    ListView list_;
    std::string query_;
};
