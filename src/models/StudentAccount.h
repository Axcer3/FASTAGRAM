#pragma once
#include "core/RollNumber.h"
#include "models/Account.h"
using namespace std;

// StudentAccount extends Account with a roll number and campus info.
class StudentAccount : public Account {
public:
    // Default constructor (used when reading from a file)
    StudentAccount() = default;

    // Normal constructor: sets up the base account + stores the roll number
    StudentAccount(const string& username, const string& displayName, const RollNumber& roll);

    // --- Overridden from Account ---

    // Human-readable type name (shown in UI)
    string typeName() const override { return "Student"; }

    // Short label under the display name, e.g. "24K-1234 - Karachi"
    string subtitle() const override;

    // Deep copy of this account (polymorphic clone)
    unique_ptr<Account> clone() const override { return make_unique<StudentAccount>(*this); }

    // Numeric tag used for file serialisation (distinguishes account types)
    int typeTag() const override;

    // --- Student-specific ---

    // Get the roll number
    const RollNumber& roll() const { return roll_; }

    // Update the roll number. Returns false if the new value is not valid.
    bool setRoll(const string& text);

protected:
    // Serialisation hooks called by Account::write / Account::read
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    RollNumber roll_;  // the student's roll number (e.g. 24K-1234)
};   