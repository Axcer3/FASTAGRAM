#include "models/SocietyAccount.h"

#include "core/TypeTag.h"

SocietyAccount::SocietyAccount(const std::string& username, const std::string& displayName,
                               const std::string& category)
    : Account(username, displayName), category_(category) {}

int SocietyAccount::typeTag() const { return TypeTag::SocietyAccount; }

void SocietyAccount::writeExtra(BinaryWriter& out) const { out.writeString(category_); }

void SocietyAccount::readExtra(BinaryReader& in) { category_ = in.readString(); }
