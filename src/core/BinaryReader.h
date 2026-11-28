#pragma once
#include <cstdint>
#include <istream>
#include <string>
#include <vector>
#include "core/Time.h"
using namespace std;

class BinaryReader {
public:
    explicit BinaryReader(istream& in) : in_(in) {}

    int32_t readInt();
    int64_t readInt64();
    bool readBool();
    string readString();
    Time readTime();
    vector<int> readInts();
    vector<string> readStrings();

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
    bool take(void* dst, size_t n);

    istream& in_;
    bool ok_ = true;
};   