#include "core/BinaryWriter.h"

BinaryWriter& BinaryWriter::writeInt(int32_t v) {
    out_.write(reinterpret_cast<const char*>(&v), sizeof v);
    return *this;
}

BinaryWriter& BinaryWriter::writeInt64(int64_t v) {
    out_.write(reinterpret_cast<const char*>(&v), sizeof v);
    return *this;
}

BinaryWriter& BinaryWriter::writeBool(bool v) {
    char c = v ? 1 : 0;
    out_.write(&c, 1);
    return *this;
}

BinaryWriter& BinaryWriter::writeString(const std::string& s) {
    writeInt(static_cast<int32_t>(s.size()));
    out_.write(s.data(), static_cast<std::streamsize>(s.size()));
    return *this;
}

BinaryWriter& BinaryWriter::writeTime(const Time& t) { return writeInt64(t.seconds()); }

BinaryWriter& BinaryWriter::writeInts(const std::vector<int>& v) {
    writeInt(static_cast<int32_t>(v.size()));
    for (int x : v) writeInt(x);
    return *this;
}

BinaryWriter& BinaryWriter::writeStrings(const std::vector<std::string>& v) {
    writeInt(static_cast<int32_t>(v.size()));
    for (const auto& s : v) writeString(s);
    return *this;
}
