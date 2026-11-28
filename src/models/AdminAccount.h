#pragma once
#include "models/Account.h"
using namespace std;

class AdminAccount : public Account {
public:
    AdminAccount() = default;
    AdminAccount(const string& username, const string& displayName) : Account(username, displayName) {}

    string typeName() const override { return "Admin"; }
    string subtitle() const override { return "Moderator"; }
    bool isAdmin() const override { return true; }
    bool canDeletePost(int) const override { return true; }
    bool canDeleteComment(int, int) const override { return true; }
    unique_ptr<Account> clone() const override { return make_unique<AdminAccount>(*this); }
    int typeTag() const override;
};   