#include "core/BinaryWriter.h"
using namespace std;

BinaryWriter& BinaryWriter::writeInt(int32_t v) {
    out_.write((const char*)&v, sizeof v);
    return *this;
}

BinaryWriter& BinaryWriter::writeInt64(int64_t v) {
    out_.write((const char*)&v, sizeof v);
    return *this;
}

BinaryWriter& BinaryWriter::writeBool(bool v) {
    char c = v ? 1 : 0;
    out_.write(&c, 1);
    return *this;
}

BinaryWriter& BinaryWriter::writeString(const string& s) {
    writeInt((int32_t)s.size());
    out_.write(s.data(), (streamsize)s.size());
    return *this;
}

BinaryWriter& BinaryWriter::writeTime(const Time& t) {
    return writeInt64(t.seconds());
}

BinaryWriter& BinaryWriter::writeInts(const vector<int>& v) {
    writeInt((int32_t)v.size());
    for (int i = 0; i < (int)v.size(); i++)
        writeInt(v[i]);
    return *this;
}

BinaryWriter& BinaryWriter::writeStrings(const vector<string>& v) {
    writeInt((int32_t)v.size());
    for (int i = 0; i < (int)v.size(); i++)
        writeString(v[i]);
    return *this;
}   