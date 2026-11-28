#pragma once
#include <string>
#include <vector>
#include "core/Result.h"
#include "models/Account.h"
using namespace std;

class Services;

class UserManager {
public:
    explicit UserManager(Services& s) : s_(s) {}

    Result signUp(const string& type, const string& username, const string& displayName,
                  const string& password, const string& extra);
    Result login(const string& username, const string& password);
    void logout();
    Result switchTo(int userId);
    Result changePassword(int userId, const string& oldPw, const string& newPw);
    Result deleteAccount(int userId);

    Account* current() const;
    int currentId() const;
    Account* byId(int id) const;
    Account* byUsername(const string& username) const;
    string nameOf(int id) const;
    string handleOf(int id) const;

    vector<Account*> search(const string& query, int viewerId) const;
    vector<Account*> suggestions(int viewerId, size_t n) const;
    Account* ensureBot();
    Account* ensureAdmin();
    void save();

private:
    Services& s_;
};   