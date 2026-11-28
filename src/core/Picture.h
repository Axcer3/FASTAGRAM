#pragma once
#include <cstddef>
#include <cstdint>

// An RGBA picture that owns its pixel buffer (4 bytes per pixel, row after row).
// Because it owns raw memory it follows the Rule of Three: the destructor frees
// the buffer, the copy constructor and copy assignment make a deep copy so two
// pictures never share (or double-free) the same pixels. Pure C++: no raylib here,
// so filters can be tested without a window.
class Picture {
public:
    Picture() = default;
    Picture(int width, int height);                               // transparent black
    Picture(int width, int height, const std::uint8_t* rgba);     // copies the pixels it is given
    Picture(const Picture& other);                                // deep copy
    Picture& operator=(const Picture& other);                     // deep copy (safe for self-assignment)
    ~Picture();                                                   // frees the buffer

    int width() const { return w_; }
    int height() const { return h_; }
    bool empty() const { return data_ == nullptr; }
    std::size_t byteSize() const { return static_cast<std::size_t>(w_) * static_cast<std::size_t>(h_) * 4; }

    std::uint8_t* data() { return data_; }
    const std::uint8_t* data() const { return data_; }

    // Pixel access: (x, y) is clamped to the picture, channel 0..3 = R,G,B,A.
    std::uint8_t& at(int x, int y, int channel);
    std::uint8_t at(int x, int y, int channel) const;

    bool operator==(const Picture& o) const;  // same size and same pixels

private:
    int w_ = 0;
    int h_ = 0;
    std::uint8_t* data_ = nullptr;   // owned, allocated with new[]
};
