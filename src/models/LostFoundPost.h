#pragma once
#include "models/Post.h"

// "Lost" or "Found" item report (X4). It starts Open and the original poster can move it to
// Claimed (the item has been returned / its owner found). The transition is one-way.
enum class LostFoundStatus { Open, Claimed };

class LostFoundPost : public Post {
public:
    LostFoundPost() = default;
    LostFoundPost(int authorId, const std::string& description, const std::string& item,
                  const std::string& location, bool lost)
        : Post(authorId, description), item_(item), location_(location), lost_(lost) {}

    PostKind kind() const override { return PostKind::LostFound; }
    std::string kindName() const override;
    std::string detailLine() const override { return item_ + " @ " + location_; }
    std::unique_ptr<Post> clone() const override { return std::make_unique<LostFoundPost>(*this); }
    int typeTag() const override;

    const std::string& item() const { return item_; }
    const std::string& location() const { return location_; }
    bool isLost() const { return lost_; }
    LostFoundStatus status() const { return status_; }
    bool isOpen() const { return status_ == LostFoundStatus::Open; }
    bool isClaimed() const { return status_ == LostFoundStatus::Claimed; }
    // Open -> Claimed. Only the original poster may do it, and only while the post is Open.
    bool claim(int requestingUserId);

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string item_;
    std::string location_;
    bool lost_ = true;
    LostFoundStatus status_ = LostFoundStatus::Open;
};
