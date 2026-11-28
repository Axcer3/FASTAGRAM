#pragma once
#include "models/Account.h"

// The practice-partner bot (M6): a normal account whose replies come from BotService.
class BotAccount : public Account {
public:
    BotAccount() = default;
    BotAccount(const std::string& username, const std::string& displayName)
        : Account(username, displayName) {}

    std::string typeName() const override { return "Practice Partner"; }
    std::string subtitle() const override { return "Bot - practise a conversation"; }
    bool isBot() const override { return true; }
    std::unique_ptr<Account> clone() const override { return std::make_unique<BotAccount>(*this); }
    int typeTag() const override;
};
