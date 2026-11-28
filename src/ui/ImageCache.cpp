#include "ui/ImageCache.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>

#include "raylib.h"

struct ImageCache::Impl {
    struct Entry {
        Texture2D tex{};
        bool ok = false;
    };
    std::map<std::string, Entry> textures;
};

namespace {

const Color kPalette[] = {{233, 84, 32, 255}, {0, 150, 136, 255}, {103, 58, 183, 255}, {233, 30, 99, 255},
                          {3, 169, 244, 255}, {76, 175, 80, 255}, {255, 152, 0, 255},  {96, 125, 139, 255}};

// Draws original artwork from a number: a gradient with a few translucent shapes.
Image generate(int n, int size = 256) {
    Color a = kPalette[(n * 3) % 8];
    Color b = kPalette[(n * 5 + 2) % 8];
    Image img = GenImageGradientLinear(size, size, (n * 37) % 180, a, b);
    unsigned seed = static_cast<unsigned>(n) * 2654435761u + 12345u;
    auto next = [&]() {
        seed = seed * 1664525u + 1013904223u;
        return static_cast<int>((seed >> 8) % 1000);
    };
    for (int i = 0; i < 4; ++i) {
        int cx = next() % size, cy = next() % size, r = size / 10 + next() % (size / 4);
        // raylib does not clip shapes: keep the whole circle inside the image (it used to overrun the buffer)
        cx = std::clamp(cx, r, size - 1 - r);
        cy = std::clamp(cy, r, size - 1 - r);
        ImageDrawCircle(&img, cx, cy, r, Color{255, 255, 255, static_cast<unsigned char>(28 + next() % 40)});
    }
    for (int i = 0; i < 2; ++i) {
        int x = next() % size, y = next() % size, w = size / 6 + next() % (size / 3);
        x = std::clamp(x, 0, size - w);
        y = std::clamp(y, 0, size - w / 3);
        ImageDrawRectangle(&img, x, y, w, w / 3, Color{0, 0, 0, static_cast<unsigned char>(18 + next() % 30)});
    }
    return img;
}

Image loadFor(const std::string& ref) {
    if (ref.rfind("gen:", 0) == 0) {
        int n = std::atoi(ref.c_str() + 4);
        return generate(n);
    }
    Image img = LoadImage(ref.c_str());
    if (img.data && (img.width > 1024 || img.height > 1024)) {
        float s = 1024.f / static_cast<float>(img.width > img.height ? img.width : img.height);
        ImageResize(&img, static_cast<int>(static_cast<float>(img.width) * s), static_cast<int>(static_cast<float>(img.height) * s));
    }
    return img;
}

// Runs the filter stack over a raylib image by way of our own Picture class.
void applyFilters(Image& img, const FilterStack& filters) {
    if (filters.empty() || !img.data) return;
    constexpr int kFilterMax = 640;   // filtering happens at display size so dragging a slider stays smooth
    if (img.width > kFilterMax || img.height > kFilterMax) {
        float s = static_cast<float>(kFilterMax) / static_cast<float>(img.width > img.height ? img.width : img.height);
        ImageResize(&img, static_cast<int>(static_cast<float>(img.width) * s), static_cast<int>(static_cast<float>(img.height) * s));
    }
    ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    Picture pic(img.width, img.height, static_cast<const std::uint8_t*>(img.data));
    filters(pic);
    std::memcpy(img.data, pic.data(), pic.byteSize());
}

}  // namespace

ImageCache& ImageCache::instance() {
    static ImageCache c;
    return c;
}

ImageCache::ImageCache() : impl_(new Impl) {}
ImageCache::~ImageCache() = default;

const std::vector<std::string>& ImageCache::filterNames() {
    static const std::vector<std::string> n = {"Original", "Mono", "Warm", "Cool", "Vivid", "Fade"};
    return n;
}

const std::vector<std::string>& ImageCache::aspectNames() {
    static const std::vector<std::string> n = {"Square", "Portrait", "Wide"};
    return n;
}

bool ImageCache::draw(const std::string& ref, const FilterStack& filters, const Rect& dst) {
    if (ref.empty() || dst.w <= 0 || dst.h <= 0) return false;
    std::string key = ref + "|" + filters.spec();
    auto it = impl_->textures.find(key);
    if (it == impl_->textures.end()) {
        if (impl_->textures.size() > 120) clear();  // keeps GPU memory bounded
        Impl::Entry e;
        Image img = loadFor(ref);
        if (img.data) {
            applyFilters(img, filters);
            e.tex = LoadTextureFromImage(img);
            SetTextureFilter(e.tex, TEXTURE_FILTER_BILINEAR);
            e.ok = e.tex.id != 0;
            UnloadImage(img);
        }
        it = impl_->textures.emplace(key, e).first;
    }
    if (!it->second.ok) return false;
    const Texture2D& t = it->second.tex;
    float tw = static_cast<float>(t.width), th = static_cast<float>(t.height);
    float want = dst.w / dst.h, have = tw / th;
    Rectangle src{0, 0, tw, th};
    if (have > want) {  // picture is wider than the box: trim the sides
        src.width = th * want;
        src.x = (tw - src.width) / 2;
    } else {            // taller: trim top and bottom
        src.height = tw / want;
        src.y = (th - src.height) / 2;
    }
    DrawTexturePro(t, src, Rectangle{dst.x, dst.y, dst.w, dst.h}, Vector2{0, 0}, 0.f, WHITE);
    return true;
}

bool ImageCache::available(const std::string& ref) {
    if (ref.rfind("gen:", 0) == 0) return true;
    std::error_code ec;
    return !ref.empty() && std::filesystem::exists(ref, ec);
}

bool ImageCache::size(const std::string& ref, int& w, int& h) {
    if (ref.rfind("gen:", 0) == 0) {
        w = h = 256;
        return true;
    }
    Image img = LoadImage(ref.c_str());
    if (!img.data) return false;
    w = img.width;
    h = img.height;
    UnloadImage(img);
    return true;
}

bool ImageCache::exportCropped(const std::string& src, const std::string& dst, int aspect, float offset) {
    Image img = loadFor(src);
    if (!img.data) return false;
    float ratio = aspect == 1 ? 4.f / 5.f : (aspect == 2 ? 16.f / 9.f : 1.f);  // width / height
    float iw = static_cast<float>(img.width), ih = static_cast<float>(img.height);
    float cw = iw, ch = iw / ratio;
    if (ch > ih) {
        ch = ih;
        cw = ih * ratio;
    }
    float slack = (iw - cw) > (ih - ch) ? (iw - cw) : (ih - ch);
    float cx = (iw - cw) / 2, cy = (ih - ch) / 2;
    if (iw - cw > 0.5f) cx += offset * slack / 2;
    else cy += offset * slack / 2;
    cx = cx < 0 ? 0 : (cx > iw - cw ? iw - cw : cx);
    cy = cy < 0 ? 0 : (cy > ih - ch ? ih - ch : cy);
    ImageCrop(&img, Rectangle{cx, cy, cw, ch});
    bool ok = ExportImage(img, dst.c_str());
    UnloadImage(img);
    return ok;
}

void ImageCache::evict(const std::string& ref) {
    for (auto it = impl_->textures.begin(); it != impl_->textures.end();) {
        if (it->first.compare(0, ref.size() + 1, ref + "|") == 0) {
            if (it->second.ok) UnloadTexture(it->second.tex);
            it = impl_->textures.erase(it);
        } else {
            ++it;
        }
    }
}

void ImageCache::clear() {
    for (auto& kv : impl_->textures)
        if (kv.second.ok) UnloadTexture(kv.second.tex);
    impl_->textures.clear();
}
