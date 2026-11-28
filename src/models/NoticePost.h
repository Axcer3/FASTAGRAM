#pragma once
#include "models/Post.h"

// Official announcement from faculty or a society (X2).
class NoticePost : public Post {
public:
    NoticePost() = default;
    NoticePost(int authorId, const std::string& text, const std::string& audience, bool urgent)
        : Post(authorId, text), audience_(audience), urgent_(urgent) {}

    PostKind kind() const override { return PostKind::Notice; }
    std::string kindName() const override { return urgent_ ? "URGENT NOTICE" : "Notice"; }
    std::string detailLine() const override { return "To: " + (audience_.empty() ? std::string("Everyone") : audience_); }
    std::unique_ptr<Post> clone() const override { return std::make_unique<NoticePost>(*this); }
    int typeTag() const override;

    const std::string& audience() const { return audience_; }
    bool urgent() const { return urgent_; }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string audience_;
    bool urgent_ = false;
};
