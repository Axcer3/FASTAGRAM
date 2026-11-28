#include "core/Filter.h"

#include <algorithm>
#include <cstdlib>
#include <vector>

namespace {
inline std::uint8_t clamp8(float v) {
    return static_cast<std::uint8_t>(v < 0.f ? 0.f : (v > 255.f ? 255.f : v + 0.5f));
}
inline float lerp(float a, float b, float t) { return a + (b - a) * t; }
}  // namespace

Filter& Filter::setStrength(int s) {
    strength_ = std::clamp(s, minStrength(), maxStrength());
    return *this;
}

void GrayscaleFilter::operator()(Picture& pic) const {
    if (pic.empty()) return;
    float t = std::clamp(amount(), 0.f, 1.f);
    std::uint8_t* p = pic.data();
    for (std::size_t i = 0; i < pic.byteSize(); i += 4) {
        float g = 0.299f * p[i] + 0.587f * p[i + 1] + 0.114f * p[i + 2];
        for (int c = 0; c < 3; ++c) p[i + c] = clamp8(lerp(p[i + c], g, t));
    }
}

void BrightnessFilter::operator()(Picture& pic) const {
    if (pic.empty()) return;
    float shift = amount() * 255.f;  // +100 % = white, -100 % = black
    std::uint8_t* p = pic.data();
    for (std::size_t i = 0; i < pic.byteSize(); i += 4)
        for (int c = 0; c < 3; ++c) p[i + c] = clamp8(p[i + c] + shift);
}

void ContrastFilter::operator()(Picture& pic) const {
    if (pic.empty()) return;
    // factor: -100 % -> 0 (flat grey), 0 % -> 1 (unchanged), +100 % -> 3
    float a = amount();
    float factor = a >= 0.f ? 1.f + 2.f * a : 1.f + a;
    std::uint8_t* p = pic.data();
    for (std::size_t i = 0; i < pic.byteSize(); i += 4)
        for (int c = 0; c < 3; ++c) p[i + c] = clamp8((p[i + c] - 128.f) * factor + 128.f);
}

void BlurFilter::operator()(Picture& pic) const {
    if (pic.empty()) return;
    int radius = static_cast<int>(amount() * 6.f + 0.5f);  // 0..6 pixel box radius
    if (radius <= 0) return;
    const int w = pic.width(), h = pic.height();
    std::vector<float> tmp(pic.byteSize());
    const std::uint8_t* src = pic.data();
    // horizontal pass
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            for (int c = 0; c < 4; ++c) {
                float sum = 0;
                for (int k = -radius; k <= radius; ++k) sum += src[(static_cast<std::size_t>(y) * w + std::clamp(x + k, 0, w - 1)) * 4 + c];
                tmp[(static_cast<std::size_t>(y) * w + x) * 4 + c] = sum / static_cast<float>(2 * radius + 1);
            }
    // vertical pass
    std::uint8_t* dst = pic.data();
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            for (int c = 0; c < 4; ++c) {
                float sum = 0;
                for (int k = -radius; k <= radius; ++k) sum += tmp[(static_cast<std::size_t>(std::clamp(y + k, 0, h - 1)) * w + x) * 4 + c];
                dst[(static_cast<std::size_t>(y) * w + x) * 4 + c] = clamp8(sum / static_cast<float>(2 * radius + 1));
            }
}

void TintFilter::operator()(Picture& pic) const {
    if (pic.empty()) return;
    float a = std::clamp(amount(), -1.f, 1.f);
    std::uint8_t* p = pic.data();
    for (std::size_t i = 0; i < pic.byteSize(); i += 4) {
        // warm: lift red, lower blue; cool: the opposite
        p[i] = clamp8(p[i] + 40.f * a);
        p[i + 1] = clamp8(p[i + 1] + 8.f * a);
        p[i + 2] = clamp8(p[i + 2] - 45.f * a);
    }
}

// --- FilterStack --------------------------------------------------------------------

FilterStack::FilterStack(const FilterStack& other) {
    for (const auto& f : other.filters_) filters_.push_back(f->clone());
}

FilterStack& FilterStack::operator=(const FilterStack& other) {
    if (this == &other) return *this;
    std::vector<std::unique_ptr<Filter>> copy;
    for (const auto& f : other.filters_) copy.push_back(f->clone());
    filters_ = std::move(copy);
    return *this;
}

const std::vector<char>& FilterStack::availableCodes() {
    static const std::vector<char> codes = {'g', 'b', 'c', 'u', 't'};
    return codes;
}

std::unique_ptr<Filter> FilterStack::makeFilter(char code, int strength) {
    std::unique_ptr<Filter> f;
    switch (code) {
        case 'g': f = std::make_unique<GrayscaleFilter>(); break;
        case 'b': f = std::make_unique<BrightnessFilter>(); break;
        case 'c': f = std::make_unique<ContrastFilter>(); break;
        case 'u': f = std::make_unique<BlurFilter>(); break;
        case 't': f = std::make_unique<TintFilter>(); break;
        default: return nullptr;
    }
    f->setStrength(strength);
    return f;
}

std::unique_ptr<Filter> FilterStack::makeFilter(char code) {
    auto f = makeFilter(code, 0);
    if (f) f->setStrength(f->defaultStrength());
    return f;
}

FilterStack FilterStack::fromPreset(int preset) {
    FilterStack s;
    switch (preset) {
        case 1: s.add(makeFilter('g', 100)); break;                                      // Mono
        case 2: s.add(makeFilter('t', 60)); break;                                       // Warm
        case 3: s.add(makeFilter('t', -60)); break;                                      // Cool
        case 4: s.add(makeFilter('c', 40)); break;                                       // Vivid
        case 5: s.add(makeFilter('b', 14)); s.add(makeFilter('c', -25)); break;          // Fade
        default: break;
    }
    return s;
}

FilterStack FilterStack::fromSpec(const std::string& spec) {
    FilterStack s;
    std::size_t i = 0;
    while (i < spec.size()) {
        std::size_t comma = spec.find(',', i);
        std::string piece = spec.substr(i, comma == std::string::npos ? std::string::npos : comma - i);
        i = comma == std::string::npos ? spec.size() : comma + 1;
        if (piece.size() < 2) continue;
        char* end = nullptr;
        long v = std::strtol(piece.c_str() + 1, &end, 10);
        if (end == piece.c_str() + 1 || *end != '\0') continue;
        if (auto f = makeFilter(piece[0], static_cast<int>(v))) s.add(std::move(f));
    }
    return s;
}

std::string FilterStack::spec() const {
    std::string out;
    for (const auto& f : filters_) {
        if (!out.empty()) out += ',';
        out += f->code();
        out += std::to_string(f->strength());
    }
    return out;
}

FilterStack& FilterStack::add(std::unique_ptr<Filter> f) {
    if (!f) return *this;
    remove(f->code());
    filters_.push_back(std::move(f));
    return *this;
}

bool FilterStack::remove(char code) {
    auto it = std::find_if(filters_.begin(), filters_.end(), [&](const auto& f) { return f->code() == code; });
    if (it == filters_.end()) return false;
    filters_.erase(it);
    return true;
}

bool FilterStack::has(char code) const { return find(code) != nullptr; }

Filter* FilterStack::find(char code) const {
    for (const auto& f : filters_)
        if (f->code() == code) return f.get();
    return nullptr;
}

void FilterStack::operator()(Picture& pic) const {
    for (const auto& f : filters_) (*f)(pic);
}
