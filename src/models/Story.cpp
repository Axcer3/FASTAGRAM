#include "models/Story.h"

#include <algorithm>

#include "core/TypeTag.h"

Story::Story(int authorId, const std::string& image, const std::string& caption)
    : authorId_(authorId), image_(image), caption_(caption), createdAt_(Time::now()) {}

int Story::typeTag() const { return TypeTag::Story; }

bool Story::isActive(const Time& now) const {
    return isHighlight() || (now - createdAt_) < kLifetimeSeconds;
}

bool Story::seenBy(int userId) const {
    return std::find(viewers_.begin(), viewers_.end(), userId) != viewers_.end();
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
