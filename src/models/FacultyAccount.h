#pragma once
#include "models/Account.h"

class FacultyAccount : public Account {
public:
    FacultyAccount() = default;
    FacultyAccount(const std::string& username, const std::string& displayName,
                   const std::string& department);

    std::string typeName() const override { return "Faculty"; }
    std::string subtitle() const override { return department_.empty() ? "Faculty" : department_; }
    bool canPostNotices() const override { return true; }
    bool canCreateEvents() const override { return true; }
    std::unique_ptr<Account> clone() const override { return std::make_unique<FacultyAccount>(*this); }
    int typeTag() const override;

    const std::string& department() const { return department_; }
    void setDepartment(const std::string& d) { department_ = d; }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string department_;
};
