#pragma once
#include <string>
#include <vector>

#include "core/Result.h"
#include "models/Account.h"

class Services;

// Accounts: sign up, log in/out, switching, searching, deleting.
class UserManager {
public:
    explicit UserManager(Services& s) : s_(s) {}

    // type: "Student", "Faculty" or "Society". extra = roll number / department / category.
    Result signUp(const std::string& type, const std::string& username, const std::string& displayName,
                  const std::string& password, const std::string& extra);
    Result login(const std::string& username, const std::string& password);
    void logout();
    Result switchTo(int userId);                      // among accounts logged in on this computer
    Result changePassword(int userId, const std::string& oldPw, const std::string& newPw);
    Result deleteAccount(int userId);                 // removes everything the account owns

    Account* current() const;
    int currentId() const;
    Account* byId(int id) const;
    Account* byUsername(const std::string& username) const;
    std::string nameOf(int id) const;                 // display name or "[deleted]"
    std::string handleOf(int id) const;               // "@username"

    std::vector<Account*> search(const std::string& query, int viewerId) const;
    std::vector<Account*> suggestions(int viewerId, std::size_t n) const;
    Account* ensureBot();
    // Admin accounts cannot be created from the sign-up form (anyone could claim it); the program
    // makes one called "admin" when none exists. Returns it.
    Account* ensureAdmin();
    void save();                                      // users.dat + users_index.txt

private:
    Services& s_;
};
