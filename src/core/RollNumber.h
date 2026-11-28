#pragma once
#include <string>

// A FAST-NUCES roll number such as "23K-0001": two-digit admission year,
// a campus letter (K, L, P, I, F, M) and a four-digit serial.
class RollNumber {
public:
    RollNumber() = default;
    explicit RollNumber(const std::string& text);

    static bool isValid(const std::string& text);
    static std::string normalise(const std::string& text);  // trims, upper-cases

    bool valid() const { return valid_; }
    const std::string& str() const { return text_; }
    int admissionYear() const;  // 2023 for "23K-0001", 0 when invalid
    std::string campus() const; // "Karachi", "Lahore", ... or ""

    bool operator==(const RollNumber& o) const { return text_ == o.text_; }
    bool operator!=(const RollNumber& o) const { return text_ != o.text_; }

private:
    std::string text_;
    bool valid_ = false;
};
