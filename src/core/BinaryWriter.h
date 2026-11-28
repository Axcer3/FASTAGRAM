#pragma once
#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

#include "core/Time.h"
using namespace std;
// Writes primitive values to a binary stream. Every call returns *this so a
// model can serialise itself as one chained expression (method chaining).
class BinaryWriter {
public:
    explicit BinaryWriter(ostream& out) : out_(out) {}

    BinaryWriter& writeInt(int32_t v);
    BinaryWriter& writeInt64(int64_t v);
    BinaryWriter& writeBool(bool v);
    BinaryWriter& writeString(const string& s);
    BinaryWriter& writeTime(const Time& t);
    BinaryWriter& writeInts(const vector<int>& v);
    BinaryWriter& writeStrings(const vector<string>& v);

private:
    ostream& out_;
};
