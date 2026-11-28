#pragma once
#include "models/Post.h"

// A short message shown on a coloured card.
class TextPost : public Post {
public:
    TextPost() = default;
    TextPost(int authorId, const std::string& caption, int backgroundSeed = 0)
        : Post(authorId, caption), backgroundSeed_(backgroundSeed) {}

    PostKind kind() const override { return PostKind::Text; }
    std::string kindName() const override { return "Text"; }
    std::unique_ptr<Post> clone() const override { return std::make_unique<TextPost>(*this); }
    int typeTag() const override;

    int backgroundSeed() const { return backgroundSeed_; }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    int backgroundSeed_ = 0;
};
