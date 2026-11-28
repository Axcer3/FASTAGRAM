#pragma once
#include "models/Account.h"

// A moderator account. Its permissions differ from everyone else's: it may delete
// any post or comment (but still only edits its own words).
class AdminAccount : public Account {
public:
    AdminAccount() = default;
    AdminAccount(const std::string& username, const std::string& displayName) : Account(username, displayName) {}

    std::string typeName() const override { return "Admin"; }
    std::string subtitle() const override { return "Moderator"; }
    bool isAdmin() const override { return true; }
    bool canDeletePost(int) const override { return true; }
    bool canDeleteComment(int, int) const override { return true; }
    std::unique_ptr<Account> clone() const override { return std::make_unique<AdminAccount>(*this); }
    int typeTag() const override;
};
