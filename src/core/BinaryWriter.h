#pragma once
#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

#include "core/Time.h"

// Writes primitive values to a binary stream. Every call returns *this so a
// model can serialise itself as one chained expression (method chaining).
class BinaryWriter {
public:
    explicit BinaryWriter(std::ostream& out) : out_(out) {}

    BinaryWriter& writeInt(int32_t v);
    BinaryWriter& writeInt64(int64_t v);
    BinaryWriter& writeBool(bool v);
    BinaryWriter& writeString(const std::string& s);
    BinaryWriter& writeTime(const Time& t);
    BinaryWriter& writeInts(const std::vector<int>& v);
    BinaryWriter& writeStrings(const std::vector<std::string>& v);

private:
    std::ostream& out_;
};
