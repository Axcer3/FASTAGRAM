#include "core/Session.h"

#include <algorithm>

Session& Session::instance() {
    static Session s;
    return s;
}

void Session::login(int userId) {
    userId_ = userId;
    remember(userId);
}

void Session::remember(int userId) {
    if (std::find(remembered_.begin(), remembered_.end(), userId) == remembered_.end())
        remembered_.push_back(userId);
}

void Session::forget(int userId) {
    remembered_.erase(std::remove(remembered_.begin(), remembered_.end(), userId), remembered_.end());
    if (userId_ == userId)
        userId_ = 0;
}