#include "core/Theme.h"
using namespace std;

Theme& Theme::instance() {
    static Theme t;
    return t;
}

Rgba Theme::background() const { return dark_ ? Rgba{18, 18, 22, 255} : Rgba{250, 250, 250, 255}; }
Rgba Theme::surface() const { return dark_ ? Rgba{30, 30, 36, 255} : Rgba{255, 255, 255, 255}; }
Rgba Theme::surfaceAlt() const { return dark_ ? Rgba{44, 44, 52, 255} : Rgba{239, 239, 242, 255}; }
Rgba Theme::text() const { return dark_ ? Rgba{240, 240, 245, 255} : Rgba{25, 25, 30, 255}; }
Rgba Theme::subtext() const { return dark_ ? Rgba{150, 150, 165, 255} : Rgba{110, 110, 125, 255}; }
Rgba Theme::border() const { return dark_ ? Rgba{62, 62, 72, 255} : Rgba{219, 219, 224, 255}; }
Rgba Theme::accent() const { return Rgba{0, 120, 215, 255}; }
Rgba Theme::accentText() const { return Rgba{255, 255, 255, 255}; }
Rgba Theme::danger() const { return Rgba{220, 53, 69, 255}; }
Rgba Theme::success() const { return Rgba{40, 167, 69, 255}; }
Rgba Theme::like() const { return Rgba{237, 73, 86, 255}; }

Rgba Theme::mix(Rgba a, Rgba b, float t) {
    auto m = [](unsigned char x, unsigned char y, float t) -> unsigned char {
        return (unsigned char)(x + (y - x) * t);
    };
    return Rgba{m(a.r, b.r, t), m(a.g, b.g, t), m(a.b, b.b, t), m(a.a, b.a, t)};
}

Rgba Theme::withAlpha(Rgba c, unsigned char a) {
    return Rgba{c.r, c.g, c.b, a};
}

Rgba Theme::avatarColor(int seed) {
    static const Rgba palette[] = {{233, 84, 32, 255}, {0, 150, 136, 255}, {103, 58, 183, 255},
                                   {233, 30, 99, 255}, {3, 169, 244, 255}, {76, 175, 80, 255},
                                   {255, 152, 0, 255}, {96, 125, 139, 255}};
    int n = (int)(sizeof palette / sizeof palette[0]);
    return palette[((seed % n) + n) % n];
}   