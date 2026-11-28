#include "core/Picture.h"

#include <algorithm>
#include <cstring>

Picture::Picture(int width, int height) {
    if (width <= 0 || height <= 0) return;
    w_ = width;
    h_ = height;
    data_ = new std::uint8_t[byteSize()]();  // zero-filled
}

Picture::Picture(int width, int height, const std::uint8_t* rgba) : Picture(width, height) {
    if (data_ && rgba) std::memcpy(data_, rgba, byteSize());
}

Picture::Picture(const Picture& other) : w_(other.w_), h_(other.h_) {
    if (other.data_) {
        data_ = new std::uint8_t[byteSize()];
        std::memcpy(data_, other.data_, byteSize());
    }
}

Picture& Picture::operator=(const Picture& other) {
    if (this == &other) return *this;
    // Allocate first: if new[] throws, *this is left unchanged.
    std::uint8_t* fresh = nullptr;
    if (other.data_) {
        fresh = new std::uint8_t[other.byteSize()];
        std::memcpy(fresh, other.data_, other.byteSize());
    }
    delete[] data_;
    data_ = fresh;
    w_ = other.w_;
    h_ = other.h_;
    return *this;
}

Picture::~Picture() { delete[] data_; }

std::uint8_t& Picture::at(int x, int y, int channel) {
    x = std::clamp(x, 0, w_ - 1);
    y = std::clamp(y, 0, h_ - 1);
    return data_[(static_cast<std::size_t>(y) * static_cast<std::size_t>(w_) + static_cast<std::size_t>(x)) * 4 +
                 static_cast<std::size_t>(channel & 3)];
}

std::uint8_t Picture::at(int x, int y, int channel) const {
    return const_cast<Picture*>(this)->at(x, y, channel);
}

bool Picture::operator==(const Picture& o) const {
    if (w_ != o.w_ || h_ != o.h_) return false;
    if (!data_ || !o.data_) return data_ == o.data_;
    return std::memcmp(data_, o.data_, byteSize()) == 0;
}
