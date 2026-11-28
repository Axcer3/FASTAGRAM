#pragma once
#include <string>
#include <vector>

#include "core/Time.h"
#include "models/Likeable.h"

// A comment on a post, or a reply to another comment (parentId != 0).
class Comment : public Likeable {
public:
    static constexpr std::size_t kMaxLength = 300;

    Comment() = default;
    Comment(int postId, int authorId, int parentId, const std::string& text);

    int typeTag() const override;

    int postId() const { return postId_; }
    int authorId() const { return authorId_; }
    int parentId() const { return parentId_; }
    bool isReply() const { return parentId_ != 0; }
    const std::string& text() const { return text_; }
    const Time& createdAt() const { return createdAt_; }

    bool setText(const std::string& t);  // false when empty or too long

    void write(BinaryWriter& out) const override;
    void read(BinaryReader& in) override;

private:
    int postId_ = 0;
    int authorId_ = 0;
    int parentId_ = 0;
    std::string text_;
    Time createdAt_;
};
