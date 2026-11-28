#include "models/ShareMessage.h"

#include "core/TypeTag.h"

using namespace std;
int ShareMessage::typeTag() const { return TypeTag::ShareMessage; }

string ShareMessage::text() const {
    return note_.empty() ? "[Shared a post]" : "[Shared a post] " + note_;
}

void ShareMessage::writeExtra(BinaryWriter &out) const { out.writeInt(postId_).writeString(note_); }

void ShareMessage::readExtra(BinaryReader &in) {
    postId_ = in.readInt();
    note_ = in.readString();
}
