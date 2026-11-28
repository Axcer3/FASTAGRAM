#include "core/BinaryReader.h"

namespace {
    constexpr int32_t maxLength = 16 * 1024 * 1024;
}

bool BinaryReader::take(void* dst, std::size_t n) {
    if (!ok_)
        return false;

    in_.read(static_cast<char*>(dst), static_cast<std::streamsize>(n));

    if (in_.gcount() != static_cast<std::streamsize>(n)) {
        ok_ = false;
        return false;
    }

    return true;
}

int32_t BinaryReader::readInt() {
    int32_t value = 0;
    take(&value, sizeof(value));
    return value;
}

int64_t BinaryReader::readInt64() {
    int64_t value = 0;
    take(&value, sizeof(value));
    return value;
}

bool BinaryReader::readBool() {
    char value = 0;
    take(&value, sizeof(value));
    return value != 0;
}

std::string BinaryReader::readString() {
    int32_t length = readInt();

    if (!ok_ || length < 0 || length > maxLength) {
        ok_ = false;
        return {};
    }

    std::string value(length, '\0');

    if (length > 0)
        take(value.data(), length);

    if (!ok_)
        return {};

    return value;
}

Time BinaryReader::readTime() {
    return Time(readInt64());
}

std::vector<int> BinaryReader::readInts() {
    int32_t count = readInt();
    std::vector<int> values;

    if (!ok_ || count < 0 || count > maxLength) {
        ok_ = false;
        return values;
    }

    for (int32_t i = 0; i < count; i++) {
        if (!ok_)
            break;

        values.push_back(readInt());
    }

    return values;
}

std::vector<std::string> BinaryReader::readStrings() {
    int32_t count = readInt();
    std::vector<std::string> values;

    if (!ok_ || count < 0 || count > maxLength) {
        ok_ = false;
        return values;
    }

    for (int32_t i = 0; i < count; i++) {
        if (!ok_)
            break;

        values.push_back(readString());
    }

    return values;
}