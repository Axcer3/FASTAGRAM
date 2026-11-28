#pragma once
#include "models/Account.h"

// A campus society's public page (X5). Societies may publish notices and events.
class SocietyAccount : public Account {
public:
    SocietyAccount() = default;
    SocietyAccount(const std::string& username, const std::string& displayName,
                   const std::string& category);

    std::string typeName() const override { return "Society"; }
    std::string subtitle() const override { return category_.empty() ? "Society" : category_ + " society"; }
    bool canPostNotices() const override { return true; }
    bool canCreateEvents() const override { return true; }
    std::unique_ptr<Account> clone() const override { return std::make_unique<SocietyAccount>(*this); }
    int typeTag() const override;

    const std::string& category() const { return category_; }
    void setCategory(const std::string& c) { category_ = c; }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string category_;
};
