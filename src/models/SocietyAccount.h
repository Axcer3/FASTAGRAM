#pragma once
#include "models/Account.h"
using namespace std;

class SocietyAccount : public Account {
public:
    SocietyAccount() = default;
    SocietyAccount(const string& username, const string& displayName,
                   const string& category);

    string typeName() const override { return "Society"; }
    string subtitle() const override {
        return category_.empty() ? "Society" : category_ + " society";
    }
    bool canPostNotices() const override { return true; }
    bool canCreateEvents() const override { return true; }
    unique_ptr<Account> clone() const override { return make_unique<SocietyAccount>(*this); }
    int typeTag() const override;

    const string& category() const { return category_; }
    void setCategory(const string& c) { category_ = c; }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    string category_;
};   