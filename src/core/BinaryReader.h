#pragma once

#include <cstdint>
#include <istream>
#include <string>
#include <vector>

#include "core/Time.h"

class BinaryReader {
public:
    explicit BinaryReader(std::istream& in) : in_(in) {}

    int32_t readInt();
    int64_t readInt64();
    bool readBool();
    std::string readString();
    Time readTime();
    std::vector<int> readInts();
    std::vector<std::string> readStrings();

    bool good() const {
        return ok_ && in_.good();
    }

    bool atEnd() {
    if (!ok_)
        return true;

    bool end = in_.peek() == EOF;

    if (end)
        in_.clear();

    return end;
}

private:
    bool take(void* dst, std::size_t n);

    std::istream& in_;
    bool ok_ = true;
};