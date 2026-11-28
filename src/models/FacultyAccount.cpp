#include "models/FacultyAccount.h"

#include "core/TypeTag.h"

FacultyAccount::FacultyAccount(const std::string& username, const std::string& displayName,
                               const std::string& department)
    : Account(username, displayName), department_(department) {}

int FacultyAccount::typeTag() const { return TypeTag::FacultyAccount; }

void FacultyAccount::writeExtra(BinaryWriter& out) const { out.writeString(department_); }

void FacultyAccount::readExtra(BinaryReader& in) { department_ = in.readString(); }
