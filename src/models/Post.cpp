#include "models/Post.h"

#include <algorithm>
#include <ostream>

#include "core/TextUtil.h"

Post::Post(int authorId, const std::string& caption)
    : authorId_(authorId), caption_(caption), createdAt_(Time::now()) {}

std::string Post::preview() const {
    return caption_.empty() ? kindName() : TextUtil::truncate(caption_, 60);
}

bool Post::visibleTo(int, const Time&) const { return true; }

void Post::edit(const std::string& newCaption) {
    caption_ = newCaption;
    editedAt_ = Time::now();
}

bool Post::isPublished(const Time& now) const {
    if (draft_) return false;
    return !scheduledAt_.isSet() || scheduledAt_ <= now;
}


std::vector<std::string> Post::hashtags() const { return TextUtil::hashtags(caption_); }
std::vector<std::string> Post::mentions() const { return TextUtil::mentions(caption_); }

std::ostream& operator<<(std::ostream& os, const Post& p) {
    return os << "[" << p.kindName() << " #" << p.id_ << " by user " << p.authorId_ << "] "
              << TextUtil::truncate(p.caption_, 40);
}

void Post::write(BinaryWriter& out) const {
    out.writeInt(authorId_).writeString(caption_).writeTime(createdAt_).writeTime(editedAt_);
    writeLikes(out);
    out.writeBool(archived_).writeBool(pinned_).writeBool(draft_);
    out.writeTime(scheduledAt_).writeInt(filter_);
    writeExtra(out);
    out.writeString(filters_.spec());  // optional trailing field: older files simply end before it
}

void Post::read(BinaryReader& in) {
    authorId_ = in.readInt();
    caption_ = in.readString();
    createdAt_ = in.readTime();
    editedAt_ = in.readTime();
    readLikes(in);
    archived_ = in.readBool();
    pinned_ = in.readBool();
    draft_ = in.readBool();
    scheduledAt_ = in.readTime();
    filter_ = in.readInt();
    readExtra(in);
    filters_ = in.atEnd() ? FilterStack::fromPreset(filter_) : FilterStack::fromSpec(in.readString());
}
