#pragma once
#include <string>

// Bonus B6: salted, iterated SHA-256 password hashing (own implementation).
class PasswordHasher {
public:
    static std::string makeSalt();
    static std::string hash(const std::string& password, const std::string& salt);
    static bool verify(const std::string& password, const std::string& salt,
                       const std::string& expectedHash);

private:
    static constexpr int kRounds = 4000;
};
