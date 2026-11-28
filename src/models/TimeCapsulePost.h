#pragma once
#include "models/Post.h"

// A post sealed until a chosen date; only its author can see it before then (X7).
class TimeCapsulePost : public Post {
public:
    TimeCapsulePost() = default;
    TimeCapsulePost(int authorId, const std::string& caption, const std::string& image,
                    const Time& unlockAt)
        : Post(authorId, caption), image_(image), unlockAt_(unlockAt) {}

    PostKind kind() const override { return PostKind::TimeCapsule; }
    std::string kindName() const override { return "Time Capsule"; }
    std::vector<std::string> images() const override;
    std::string detailLine() const override { return "Unlocks " + unlockAt_.format(); }
    bool visibleTo(int viewerId, const Time& now) const override;
    std::unique_ptr<Post> clone() const override { return std::make_unique<TimeCapsulePost>(*this); }
    int typeTag() const override;

    const Time& unlockAt() const { return unlockAt_; }
    bool sealed(const Time& now) const { return now < unlockAt_; }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string image_;
    Time unlockAt_;
};
