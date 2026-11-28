#include "core/RollNumber.h"
#include <cctype>
using namespace std;

string RollNumber::normalise(const string& text) {
    string out;

    for (int i = 0; i < text.size(); i++) {
        char c = text[i];

        if (!isspace(c)) {
            out += toupper(c);
        }
    }

    return out;
}

bool RollNumber::isValid(const string& raw) {
    string t = normalise(raw);

    if (t.size() != 8)
        return false;

    if (!isdigit(t[0]) || !isdigit(t[1]))
        return false;

    string campuses = "KLPIFM";
    bool found = false;

    for (int i = 0; i < campuses.size(); i++) {
        if (campuses[i] == t[2]) {
            found = true;
            break;
        }
    }

    if (!found)
        return false;

    if (t[3] != '-')
        return false;

    if (!isdigit(t[4]) || !isdigit(t[5]) ||
        !isdigit(t[6]) || !isdigit(t[7]))
        return false;

    return true;
}

RollNumber::RollNumber(const string& text) {
    text_ = normalise(text);
    valid_ = isValid(text_);
}

int RollNumber::admissionYear() const {
    if (!valid_)
        return 0;

    return 2000 + (text_[0] - '0') * 10 + (text_[1] - '0');
}

string RollNumber::campus() const {
    if (!valid_)
        return "";

    if (text_[2] == 'K') return "Karachi";
    if (text_[2] == 'L') return "Lahore";
    if (text_[2] == 'P') return "Peshawar";
    if (text_[2] == 'I') return "Islamabad";
    if (text_[2] == 'F') return "Faisalabad";
    if (text_[2] == 'M') return "Multan";

    return "";
}