#pragma once
#include <vector>

// Who is logged in right now, plus the accounts remembered for quick switching.
class Session {
public:
    static Session& instance();

    void login(int userId);
    void logout() { userId_ = 0; }
    bool loggedIn() const { return userId_ != 0; }
    int userId() const { return userId_; }

    void remember(int userId);
    void forget(int userId);
    const std::vector<int>& remembered() const { return remembered_; }

private:
    Session() = default;
    int userId_ = 0;
    std::vector<int> remembered_;
};
