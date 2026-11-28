#include "models/Story.h"
#include "core/TypeTag.h"
using namespace std;

Story::Story(int authorId, const string& image, const string& caption)
    : authorId_(authorId), image_(image), caption_(caption), createdAt_(Time::now()) {}

int Story::typeTag() const {
    return TypeTag::Story;
}

bool Story::isActive(const Time& now) const {
    return isHighlight() || (now - createdAt_) < kLifetimeSeconds;
}

bool Story::seenBy(int userId) const {
    for (int i = 0; i < (int)viewers_.size(); i++)
        if (viewers_[i] == userId) return true;
    return false;
}

bool Story::markViewed(int userId) {
    if (userId == authorId_ || seenBy(userId)) return false;
    viewers_.push_back(userId);
    return true;
}

void Story::write(BinaryWriter& out) const {
    out.writeInt(authorId_).writeString(image_).writeString(caption_).writeTime(createdAt_);
    out.writeInts(viewers_).writeString(highlightTitle_);
}

void Story::read(BinaryReader& in) {
    authorId_ = in.readInt();
    image_ = in.readString();
    caption_ = in.readString();
    createdAt_ = in.readTime();
    viewers_ = in.readInts();
    highlightTitle_ = in.readString();
}   