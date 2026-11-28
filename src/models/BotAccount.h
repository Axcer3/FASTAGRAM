#pragma once
#include "models/Account.h"
using namespace std;

class BotAccount : public Account {
public:
    BotAccount() = default;
    BotAccount(const string& username, const string& displayName)
        : Account(username, displayName) {}

    string typeName() const override { return "Practice Partner"; }
    string subtitle() const override { return "Bot - practise a conversation"; }
    bool isBot() const override { return true; }
    unique_ptr<Account> clone() const override { return make_unique<BotAccount>(*this); }
    int typeTag() const override;
};   