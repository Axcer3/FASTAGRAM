#pragma once
#include <algorithm>

#include "models/Post.h"

// Up to five swipeable pictures (P3). The post owns its image list and pages through it with operator[].
class CarouselPost : public Post {
public:
    static constexpr std::size_t kMaxImages = 5;

    CarouselPost() = default;
    CarouselPost(int authorId, const std::string& caption, const std::vector<std::string>& images)
        : Post(authorId, caption), images_(images.begin(), images.begin() + static_cast<long>(std::min(images.size(), kMaxImages))) {}

    PostKind kind() const override { return PostKind::Carousel; }
    std::string kindName() const override { return "Carousel"; }
    std::vector<std::string> images() const override { return images_; }
    std::size_t imageCount() const override { return count(); }
    std::string imageAt(std::size_t i) const override { return (*this)[i]; }
    std::string detailLine() const override { return std::to_string(images_.size()) + " photos"; }
    std::unique_ptr<Post> clone() const override { return std::make_unique<CarouselPost>(*this); }
    int typeTag() const override;

    bool addImage(const std::string& path);  // false once the limit is reached

    std::size_t count() const { return images_.size(); }
    const std::string& operator[](std::size_t i) const { return images_.at(i); }  // throws std::out_of_range

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::vector<std::string> images_;
};
