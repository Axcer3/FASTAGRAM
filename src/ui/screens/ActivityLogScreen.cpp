#include "ui/screens/ActivityLogScreen.h"

#include "ui/Style.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"

void ActivityLogScreen::refresh() {
    list_.clear();
    auto lines = ctx_.services.activity().forUser(ctx_.me(), 100);
    if (lines.empty()) {
        list_.add(std::make_unique<EmptyState>("Nothing recorded yet.", Icon::Calendar));
        return;
    }
    list_.add(std::make_unique<Label>("Your last " + std::to_string(lines.size()) + " actions", LabelStyle::Subtle));
    for (auto it = lines.rbegin(); it != lines.rend(); ++it) {
        std::string line = *it;
        auto bar = line.find("| user#");   // hide the technical user id column
        auto next = bar == std::string::npos ? bar : line.find('|', bar + 1);
        if (next != std::string::npos) line = line.substr(0, bar) + "|" + line.substr(next + 1);
        list_.add(std::make_unique<Label>(line, LabelStyle::Body), Style::kPad);
    }
}

void ActivityLogScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void ActivityLogScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
