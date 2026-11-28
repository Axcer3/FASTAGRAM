#include "services/TextIndex.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>

#include "core/TextUtil.h"

static void makeParent(const std::string& path) {
    std::error_code ec;
    std::filesystem::path p(path);
    if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path(), ec);
}

void TextIndex::rebuildUsers(const Repository<Account>& accounts) const {
    makeParent(usersPath_);
    std::ofstream f(usersPath_, std::ios::trunc);
    for (const auto& a : accounts.items()) f << a->id() << ',' << a->username() << ',' << a->typeName() << '\n';
}

void TextIndex::rebuildTags(const Repository<Post>& posts, const Time& now) const {
    std::map<std::string, int> counts;
    for (const auto& p : posts.items()) {
        if (!p->isPublished(now) || p->archived()) continue;
        for (const auto& tag : p->hashtags()) ++counts[tag];
    }
    std::vector<std::pair<std::string, int>> sorted(counts.begin(), counts.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        return a.second != b.second ? a.second > b.second : a.first < b.first;
    });
    makeParent(tagsPath_);
    std::ofstream f(tagsPath_, std::ios::trunc);
    for (const auto& kv : sorted) f << kv.first << ' ' << kv.second << '\n';
}

std::vector<std::pair<std::string, int>> TextIndex::topTags(std::size_t n) const {
    std::vector<std::pair<std::string, int>> out;
    std::ifstream f(tagsPath_);
    std::string tag;
    int count = 0;
    while (out.size() < n && (f >> tag >> count)) out.emplace_back(tag, count);
    return out;
}

std::vector<std::string> TextIndex::tagsStartingWith(const std::string& prefix, std::size_t n) const {
    std::vector<std::string> out;
    std::string p = TextUtil::lower(prefix);
    for (const auto& kv : topTags(1000)) {
        if (TextUtil::startsWith(kv.first, p)) out.push_back(kv.first);
        if (out.size() >= n) break;
    }
    return out;
}
