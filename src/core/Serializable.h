#pragma once
#include "core/BinaryReader.h"
#include "core/BinaryWriter.h"

// Interface implemented by every model that is stored in a binary file.
// A record is [type tag][size][id][fields...]; the Repository writes the tag,
// size and id, and the object writes its own fields.
class Serializable {
public:
    virtual ~Serializable() = default;
    virtual int typeTag() const = 0;
    virtual void write(BinaryWriter& out) const = 0;
    virtual void read(BinaryReader& in) = 0;
};
