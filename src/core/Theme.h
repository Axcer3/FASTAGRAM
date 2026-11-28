#pragma once

// Plain colour value so the Core layer does not depend on raylib.
struct Rgba {
    unsigned char r, g, b, a;
};

// Light/dark palette. Every screen reads colours from here each frame, so a
// change is visible everywhere immediately (integration rule: themes).
class Theme {
public:
    static Theme& instance();

    bool dark() const { return dark_; }
    void setDark(bool d) { dark_ = d; }
    void toggle() { dark_ = !dark_; }

    Rgba background() const;
    Rgba surface() const;
    Rgba surfaceAlt() const;
    Rgba text() const;
    Rgba subtext() const;
    Rgba border() const;
    Rgba accent() const;
    Rgba accentText() const;
    Rgba danger() const;
    Rgba success() const;
    Rgba like() const;

    static Rgba mix(Rgba a, Rgba b, float t);
    static Rgba withAlpha(Rgba c, unsigned char a);
    static Rgba avatarColor(int seed);

private:
    Theme() = default;
    bool dark_ = false;
};
