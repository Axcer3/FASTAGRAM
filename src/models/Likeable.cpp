#include "models/Likeable.h"

#include <algorithm>

bool Likeable::toggleLike(int userId) {
    auto it = std::find(likes_.begin(), likes_.end(), userId);
    if (it != likes_.end()) {
        likes_.erase(it);
        return false;
    }
    likes_.push_back(userId);
    return true;
}

bool Likeable::likedBy(int userId) const {
    return std::find(likes_.begin(), likes_.end(), userId) != likes_.end();
}
