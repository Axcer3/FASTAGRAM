#include "models/StudentAccount.h"

#include "core/TypeTag.h"

StudentAccount::StudentAccount(const std::string& username, const std::string& displayName,
                               const RollNumber& roll)
    : Account(username, displayName), roll_(roll) {}

int StudentAccount::typeTag() const { return TypeTag::StudentAccount; }

std::string StudentAccount::subtitle() const {
    if (!roll_.valid()) return "Student";
    return roll_.str() + " - " + roll_.campus();
}

bool StudentAccount::setRoll(const std::string& text) {
    RollNumber r(text);
    if (!r.valid()) return false;
    roll_ = r;
    return true;
}

void StudentAccount::writeExtra(BinaryWriter& out) const { out.writeString(roll_.str()); }

void StudentAccount::readExtra(BinaryReader& in) { roll_ = RollNumber(in.readString()); }
