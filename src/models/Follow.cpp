#include "models/Follow.h"
#include "core/TypeTag.h"
using namespace std;

int Follow::typeTag() const {
    return TypeTag::Follow;
}

void Follow::write(BinaryWriter& out) const {
    out.writeInt(fromId_).writeInt(toId_).writeInt((int)relation_);
}

void Follow::read(BinaryReader& in) {
    fromId_ = in.readInt();
    toId_ = in.readInt();
    int r = in.readInt();
    relation_ = (r >= 0 && r <= 5) ? (Relation)r : Relation::Following;
}   