#pragma once
#include "models/Post.h"

using namespace std;
// Official announcement from faculty or a society (X2).
class NoticePost : public Post {
public:
    NoticePost() = default;
    NoticePost(int authorId, const string& text, const string& audience, bool urgent)
        : Post(authorId, text), audience_(audience), urgent_(urgent) {}

    PostKind kind() const override { return PostKind::Notice; }
    string kindName() const override { return urgent_ ? "URGENT NOTICE" : "Notice"; }
    string detailLine() const override { return "To: " + (audience_.empty() ? string("Everyone") : audience_); }
    unique_ptr<Post> clone() const override { return make_unique<NoticePost>(*this); }
    int typeTag() const override;

    const string& audience() const { return audience_; }
    bool urgent() const { return urgent_; }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    string audience_;
    bool urgent_ = false;
};
