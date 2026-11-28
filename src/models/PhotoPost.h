#pragma once
#include "models/Post.h"

// One picture with a caption. The image is a file path or "gen:<n>" for a built-in generated picture.
class PhotoPost : public Post {
public:
    PhotoPost() = default;
    PhotoPost(int authorId, const std::string& caption, const std::string& image)
        : Post(authorId, caption), image_(image) {}

    PostKind kind() const override { return PostKind::Photo; }
    std::string kindName() const override { return "Photo"; }
    std::vector<std::string> images() const override { return {image_}; }
    std::unique_ptr<Post> clone() const override { return std::make_unique<PhotoPost>(*this); }
    int typeTag() const override;

    const std::string& image() const { return image_; }
    void setImage(const std::string& p) { image_ = p; }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string image_;
};
