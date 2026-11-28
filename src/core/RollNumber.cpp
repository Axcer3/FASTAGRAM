#include "core/RollNumber.h"

#include <cctype>

std::string RollNumber::normalise(const std::string& text) {
    std::string out;
    for (char c : text)
        if (!std::isspace(static_cast<unsigned char>(c)))
            out += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return out;
}

bool RollNumber::isValid(const std::string& raw) {
    std::string t = normalise(raw);
    if (t.size() != 8)
        return false;
    auto digit = [&](int i) { return std::isdigit(static_cast<unsigned char>(t[i])) != 0; };
    if (!digit(0) || !digit(1))
        return false;
    if (std::string("KLPIFM").find(t[2]) == std::string::npos)
        return false;
    if (t[3] != '-')
        return false;
    return digit(4) && digit(5) && digit(6) && digit(7);
}

RollNumber::RollNumber(const std::string& text) {
    text_ = normalise(text);
    valid_ = isValid(text_);
}

int RollNumber::admissionYear() const {
    if (!valid_)
        return 0;
    return 2000 + (text_[0] - '0') * 10 + (text_[1] - '0');
}

std::string RollNumber::campus() const {
    if (!valid_)
        return "";
    switch (text_[2]) {
        case 'K': return "Karachi";
        case 'L': return "Lahore";
        case 'P': return "Peshawar";
        case 'I': return "Islamabad";
        case 'F': return "Faisalabad";
        case 'M': return "Multan";
    }
    return "";
}