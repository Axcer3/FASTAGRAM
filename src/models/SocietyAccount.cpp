#include "models/SocietyAccount.h"
#include "core/TypeTag.h"
using namespace std;

SocietyAccount::SocietyAccount(const string& username,
                              const string& displayName,
                              const string& category)
    : Account(username, displayName), category_(category) {
}

int SocietyAccount::typeTag() const {
    return TypeTag::SocietyAccount;
}

void SocietyAccount::writeExtra(BinaryWriter& out) const {
    out.writeString(category_);
}

void SocietyAccount::readExtra(BinaryReader& in) {
    category_ = in.readString();
}