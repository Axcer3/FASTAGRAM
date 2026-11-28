#include "models/Comment.h"

#include <algorithm>

#include "core/TextUtil.h"
#include "core/TypeTag.h"

Comment::Comment(int postId, int authorId, int parentId, const std::string& text)
    : postId_(postId), authorId_(authorId), parentId_(parentId), text_(text), createdAt_(Time::now()) {}

int Comment::typeTag() const { return TypeTag::Comment; }

bool Comment::setText(const std::string& t) {
    std::string s = TextUtil::trim(t);
    if (s.empty() || s.size() > kMaxLength) return false;
    text_ = s;
    return true;
}


void Comment::write(BinaryWriter& out) const {
    out.writeInt(postId_).writeInt(authorId_).writeInt(parentId_).writeString(text_);
    out.writeTime(createdAt_);
    writeLikes(out);
}

void Comment::read(BinaryReader& in) {
    postId_ = in.readInt();
    authorId_ = in.readInt();
    parentId_ = in.readInt();
    text_ = in.readString();
    createdAt_ = in.readTime();
    readLikes(in);
}
