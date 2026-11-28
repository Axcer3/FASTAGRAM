#pragma once
#include <string>

using namespace std;
// Bonus B6: salted, iterated SHA-256 password hashing (own implementation).
class PasswordHasher {
public:
    static string makeSalt();
    static string hash(const string& password, const string& salt);
    static bool verify(const string& password, const string& salt,
                       const string& expectedHash);

private:
    static constexpr int kRounds = 4000;
};
