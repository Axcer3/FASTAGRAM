#pragma once
#include "core/RollNumber.h"
#include "models/Account.h"

class StudentAccount : public Account {
public:
    StudentAccount() = default;
    StudentAccount(const std::string& username, const std::string& displayName, const RollNumber& roll);

    std::string typeName() const override { return "Student"; }
    std::string subtitle() const override;
    std::unique_ptr<Account> clone() const override { return std::make_unique<StudentAccount>(*this); }
    int typeTag() const override;

    const RollNumber& roll() const { return roll_; }
    bool setRoll(const std::string& text);  // false when not a valid roll number

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    RollNumber roll_;
};
