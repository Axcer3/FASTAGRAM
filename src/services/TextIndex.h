#pragma once
#include <string>
#include <utility>
#include <vector>

#include "models/Account.h"
#include "models/Post.h"
#include "services/Repository.h"

// users_index.txt and tags.txt: human-readable indexes rebuilt from the binary files.
class TextIndex {
public:
    TextIndex(std::string usersIndexPath, std::string tagsPath)
        : usersPath_(std::move(usersIndexPath)), tagsPath_(std::move(tagsPath)) {}

    void rebuildUsers(const Repository<Account>& accounts) const;  // "id,username,type"
    void rebuildTags(const Repository<Post>& posts, const Time& now) const;  // "tag count", busiest first
    std::vector<std::pair<std::string, int>> topTags(std::size_t n) const;
    std::vector<std::string> tagsStartingWith(const std::string& prefix, std::size_t n) const;

private:
    std::string usersPath_;
    std::string tagsPath_;
};
