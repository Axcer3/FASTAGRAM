#include "models/Badge.h"

const std::vector<std::unique_ptr<Badge>>& BadgeCatalog::all() {
    static const std::vector<std::unique_ptr<Badge>> list = [] {
        std::vector<std::unique_ptr<Badge>> v;
        v.push_back(std::make_unique<FirstPostBadge>());
        v.push_back(std::make_unique<CampusVoiceBadge>());
        v.push_back(std::make_unique<PopularBadge>());
        v.push_back(std::make_unique<CrowdFavouriteBadge>());
        v.push_back(std::make_unique<StreakBadge>(3));
        return v;
    }();
    return list;
}

std::vector<std::string> BadgeCatalog::earnedNames(const BadgeStats& stats) {
    std::vector<std::string> out;
    for (const auto& b : all())
        if (b->earned(stats)) out.push_back(b->name(stats));
    return out;
}
