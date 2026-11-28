#pragma once
#include <vector>

#include "models/Entity.h"

// Shared "like" behaviour (posts and comments both inherit it), implemented once:
// a list of the ids of the people who liked the item.
class Likeable : public Entity {
public:
    bool toggleLike(int userId);         // returns true when the item is now liked
    bool likedBy(int userId) const;
    int likeCount() const { return static_cast<int>(likes_.size()); }
    const std::vector<int>& likes() const { return likes_; }

protected:
    void writeLikes(BinaryWriter& out) const { out.writeInts(likes_); }
    void readLikes(BinaryReader& in) { likes_ = in.readInts(); }

private:
    std::vector<int> likes_;
};
