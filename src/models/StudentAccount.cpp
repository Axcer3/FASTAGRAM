#include "models/StudentAccount.h"
#include "core/TypeTag.h"
using namespace std;

// Constructor: calls the base Account constructor, then stores the roll number.
StudentAccount::StudentAccount(const string& username, const string& displayName,
                               const RollNumber& roll)
    : Account(username, displayName), roll_(roll) {
}

// Tells the system what kind of account this is (used for polymorphism)
int StudentAccount::typeTag() const {
    return TypeTag::StudentAccount;
}

// Returns a short label shown under the display name.
// If the roll number is valid, shows "ROLL-Campus"; otherwise just "Student".
string StudentAccount::subtitle() const {
    if (!roll_.valid())
        return "Student";
    return roll_.str() + " - " + roll_.campus();
}

// Let the user update their roll number. Returns false if the new value is invalid.
bool StudentAccount::setRoll(const string& text) {
    RollNumber r(text);
    if (!r.valid())
        return false;
    roll_ = r;
    return true;
}

// --- Serialisation (extra fields beyond the base Account) ---

void StudentAccount::writeExtra(BinaryWriter& out) const {
    out.writeString(roll_.str());
}

void StudentAccount::readExtra(BinaryReader& in) {
    roll_ = RollNumber(in.readString());
}   