#include "ui/Gfx.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>

#include "core/TextUtil.h"
#include "raylib.h"
#include "ui/ImageCache.h"
#include "ui/Style.h"

namespace {

Font gFont{};
bool gCustomFont = false;

Color col(Rgba c) { return Color{c.r, c.g, c.b, c.a}; }
Font& font() {
    static bool init = false;
    if (!init) {
        gFont = GetFontDefault();
        init = true;
    }
    return gFont;
}
float spacing(float size) { return size * 0.06f; }

// raylib only fills triangles whose corners run counter-clockwise, so fix the order.
void drawTri(Vector2 a, Vector2 b, Vector2 c, Color color) {
    float cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (cross > 0) std::swap(b, c);
    DrawTriangle(a, b, c, color);
}

}  // namespace

// --- window --------------------------------------------------------------------

void Gfx::createWindow(int w, int h, const std::string& title, int minW, int minH) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(w, h, title.c_str());
    SetWindowMinSize(minW, minH);
    SetTargetFPS(60);
    SetExitKey(0);  // Esc means "back", not "quit"
    font();
}

void Gfx::closeWindow() {
    ImageCache::instance().clear();
    if (gCustomFont) UnloadFont(gFont);
    CloseWindow();
}

void Gfx::setCursor(Cursor c) {
    static int current = -1;
    int want = c == Cursor::Hand ? MOUSE_CURSOR_POINTING_HAND : c == Cursor::Text ? MOUSE_CURSOR_IBEAM : MOUSE_CURSOR_DEFAULT;
    if (want == current) return;   // only talk to the window system when the shape changes
    SetMouseCursor(want);
    current = want;
}

std::string Gfx::iconName(Icon icon) {
    switch (icon) {
        case Icon::Home: return "Home";
        case Icon::Search: return "Explore";
        case Icon::Plus: return "New post";
        case Icon::Bell: return "Notifications";
        case Icon::User: return "Profile";
        case Icon::Heart: case Icon::HeartFilled: return "Like";
        case Icon::Comment: return "Comments";
        case Icon::Send: return "Share";
        case Icon::Bookmark: case Icon::BookmarkFilled: return "Save";
        case Icon::Back: return "Back";
        case Icon::Chat: return "Messages";
        case Icon::Gear: return "Settings";
        case Icon::Dots: return "More options";
        case Icon::Close: return "Close";
        case Icon::Check: return "Done";
        case Icon::Lock: return "Private";
        case Icon::Pin: return "Pin";
        case Icon::Board: return "Study groups";
        case Icon::Image: return "Pictures";
        case Icon::Calendar: return "Events";
    }
    return "";
}

bool Gfx::shouldClose() { return WindowShouldClose(); }
void Gfx::beginFrame(Rgba bg) {
    BeginDrawing();
    ClearBackground(col(bg));
}
void Gfx::endFrame() { EndDrawing(); }
int Gfx::width() { return GetScreenWidth(); }
int Gfx::height() { return GetScreenHeight(); }
float Gfx::dt() { return GetFrameTime(); }
double Gfx::time() { return GetTime(); }
void Gfx::toggleFullscreen() { ToggleFullscreen(); }
bool Gfx::isFullscreen() { return IsWindowFullscreen(); }

void Gfx::setWindowIcon() {
    Image icon = GenImageGradientLinear(64, 64, 45, Color{0, 120, 215, 255}, Color{103, 58, 183, 255});
    ImageDrawCircle(&icon, 32, 32, 18, Color{255, 255, 255, 230});
    ImageDrawCircle(&icon, 32, 32, 10, Color{0, 120, 215, 255});
    SetWindowIcon(icon);
    UnloadImage(icon);
}

void Gfx::loadFont(const std::string& path) {
    std::error_code ec;
    if (!std::filesystem::exists(path, ec)) return;
    int codepoints[224];
    for (int i = 0; i < 224; ++i) codepoints[i] = 32 + i;  // Basic Latin + Latin-1
    Font f = LoadFontEx(path.c_str(), 40, codepoints, 224);
    if (f.texture.id == 0) return;
    SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
    if (gCustomFont) UnloadFont(gFont);
    gFont = f;
    gCustomFont = true;
}

// --- shapes --------------------------------------------------------------------

void Gfx::fillRect(const Rect& r, Rgba c) { DrawRectangle(static_cast<int>(r.x), static_cast<int>(r.y), static_cast<int>(r.w), static_cast<int>(r.h), col(c)); }

void Gfx::fillRound(const Rect& r, float radius, Rgba c) {
    if (r.w <= 0 || r.h <= 0) return;
    float roundness = std::min(1.f, radius * 2 / std::max(1.f, std::min(r.w, r.h)));
    DrawRectangleRounded(Rectangle{r.x, r.y, r.w, r.h}, roundness, 8, col(c));
}

void Gfx::outlineRound(const Rect& r, float radius, float thick, Rgba c) {
    if (r.w <= 0 || r.h <= 0) return;
    float roundness = std::min(1.f, radius * 2 / std::max(1.f, std::min(r.w, r.h)));
    DrawRectangleRoundedLines(Rectangle{r.x, r.y, r.w, r.h}, roundness, 8, thick, col(c));
}

void Gfx::line(float x1, float y1, float x2, float y2, float thick, Rgba c) { DrawLineEx(Vector2{x1, y1}, Vector2{x2, y2}, thick, col(c)); }
void Gfx::circle(float cx, float cy, float r, Rgba c) { DrawCircle(static_cast<int>(cx), static_cast<int>(cy), r, col(c)); }
void Gfx::ring(float cx, float cy, float r, float thick, Rgba c) { DrawRing(Vector2{cx, cy}, std::max(0.f, r - thick / 2), r + thick / 2, 0, 360, 40, col(c)); }
void Gfx::arc(float cx, float cy, float r, float thick, float a0, float a1, Rgba c) { DrawRing(Vector2{cx, cy}, std::max(0.f, r - thick / 2), r + thick / 2, a0, a1, 24, col(c)); }
void Gfx::triangle(float x1, float y1, float x2, float y2, float x3, float y3, Rgba c) { drawTri(Vector2{x1, y1}, Vector2{x2, y2}, Vector2{x3, y3}, col(c)); }

void Gfx::clip(const Rect& r) { BeginScissorMode(static_cast<int>(r.x), static_cast<int>(r.y), static_cast<int>(std::max(0.f, r.w)), static_cast<int>(std::max(0.f, r.h))); }
void Gfx::unclip() { EndScissorMode(); }

// --- text ----------------------------------------------------------------------

float Gfx::textWidth(const std::string& s, float size) {
    if (s.empty()) return 0;
    return MeasureTextEx(font(), s.c_str(), size, spacing(size)).x;
}

void Gfx::text(const std::string& s, float x, float y, float size, Rgba c, bool bold) {
    if (s.empty()) return;
    DrawTextEx(font(), s.c_str(), Vector2{x, y}, size, spacing(size), col(c));
    if (bold) DrawTextEx(font(), s.c_str(), Vector2{x + 0.7f, y}, size, spacing(size), col(c));
}

void Gfx::textIn(const Rect& r, const std::string& s, float size, Rgba c, Align a, bool bold) {
    std::string t = ellipsize(s, size, r.w);
    float w = textWidth(t, size);
    float x = a == Align::Left ? r.x : (a == Align::Center ? r.x + (r.w - w) / 2 : r.right() - w);
    text(t, x, r.y + (r.h - size) / 2, size, c, bold);
}

std::string Gfx::ellipsize(const std::string& s, float size, float maxWidth) {
    if (textWidth(s, size) <= maxWidth) return s;
    std::string t = s;
    while (!t.empty() && textWidth(t + "...", size) > maxWidth) TextUtil::popLastChar(t);
    return t + "...";
}

std::vector<std::string> Gfx::wrap(const std::string& s, float size, float maxWidth) {
    std::vector<std::string> lines;
    for (const std::string& para : TextUtil::split(s, '\n')) {
        std::string cur;
        for (const std::string& word : TextUtil::split(para, ' ')) {
            std::string trial = cur.empty() ? word : cur + " " + word;
            if (textWidth(trial, size) <= maxWidth || cur.empty()) {
                cur = trial;
                // A single word wider than the line is cut into pieces.
                while (textWidth(cur, size) > maxWidth && cur.size() > 1) {
                    std::string head = cur;
                    std::string tail;
                    while (head.size() > 1 && textWidth(head, size) > maxWidth) {
                        std::size_t before = head.size();
                        TextUtil::popLastChar(head);
                        tail = cur.substr(head.size());
                        if (head.size() == before) break;
                    }
                    lines.push_back(head);
                    cur = tail;
                }
            } else {
                lines.push_back(cur);
                cur = word;
            }
        }
        lines.push_back(cur);
    }
    return lines;
}

// --- composite pieces ----------------------------------------------------------

void Gfx::avatar(float cx, float cy, float radius, int seed, const std::string& label) {
    circle(cx, cy, radius, Theme::avatarColor(seed));
    std::string initial = label.empty() ? "?" : label.substr(0, 1);
    for (auto& ch : initial) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    float size = radius * 1.0f;
    float w = textWidth(initial, size);
    text(initial, cx - w / 2, cy - size / 2, size, Rgba{255, 255, 255, 255}, true);
}

void Gfx::picture(const std::string& ref, const Rect& r, const FilterStack& filters) {
    if (ImageCache::instance().draw(ref, filters, r)) return;
    Theme& t = Theme::instance();
    fillRect(r, t.surfaceAlt());
    icon(Icon::Image, Rect{r.cx() - 14, r.cy() - 22, 28, 28}, t.subtext());
    textIn(Rect{r.x, r.cy() + 8, r.w, 18}, "Picture not found", Style::kFontSmall, t.subtext(), Align::Center);
}

void Gfx::badge(float cx, float cy, int count, Rgba bg) {
    if (count <= 0) return;
    std::string s = count > 99 ? "99+" : std::to_string(count);
    float w = std::max(16.f, textWidth(s, 11) + 8);
    fillRound(Rect{cx - w / 2, cy - 8, w, 16}, 8, bg);
    text(s, cx - textWidth(s, 11) / 2, cy - 5.5f, 11, Rgba{255, 255, 255, 255}, true);
}

void Gfx::icon(Icon ic, const Rect& r, Rgba c, float thick) {
    float s = std::min(r.w, r.h);
    float ox = r.x + (r.w - s) / 2, oy = r.y + (r.h - s) / 2;
    auto X = [&](float u) { return ox + u * s; };
    auto Y = [&](float v) { return oy + v * s; };
    auto L = [&](float a, float b, float cc, float d) { line(X(a), Y(b), X(cc), Y(d), thick, c); };
    switch (ic) {
        case Icon::Home:
            L(0.1f, 0.48f, 0.5f, 0.12f); L(0.5f, 0.12f, 0.9f, 0.48f);
            L(0.22f, 0.4f, 0.22f, 0.88f); L(0.78f, 0.4f, 0.78f, 0.88f); L(0.22f, 0.88f, 0.78f, 0.88f);
            break;
        case Icon::Search:
            ring(X(0.43f), Y(0.43f), s * 0.28f, thick, c); L(0.64f, 0.64f, 0.9f, 0.9f);
            break;
        case Icon::Plus:
            outlineRound(Rect{X(0.12f), Y(0.12f), s * 0.76f, s * 0.76f}, s * 0.2f, thick, c);
            L(0.5f, 0.3f, 0.5f, 0.7f); L(0.3f, 0.5f, 0.7f, 0.5f);
            break;
        case Icon::Bell:
            arc(X(0.5f), Y(0.4f), s * 0.28f, thick, 180, 360, c);
            L(0.22f, 0.4f, 0.16f, 0.72f); L(0.78f, 0.4f, 0.84f, 0.72f); L(0.16f, 0.72f, 0.84f, 0.72f);
            circle(X(0.5f), Y(0.84f), s * 0.07f, c);
            break;
        case Icon::User:
            ring(X(0.5f), Y(0.32f), s * 0.18f, thick, c);
            arc(X(0.5f), Y(0.9f), s * 0.34f, thick, 180, 360, c);
            break;
        case Icon::Heart:
            arc(X(0.33f), Y(0.35f), s * 0.17f, thick, 135, 360, c);
            arc(X(0.67f), Y(0.35f), s * 0.17f, thick, 180, 405, c);
            L(0.21f, 0.47f, 0.5f, 0.86f); L(0.79f, 0.47f, 0.5f, 0.86f);
            break;
        case Icon::HeartFilled:
            circle(X(0.335f), Y(0.36f), s * 0.2f, c); circle(X(0.665f), Y(0.36f), s * 0.2f, c);
            triangle(X(0.145f), Y(0.45f), X(0.855f), Y(0.45f), X(0.5f), Y(0.88f), c);
            break;
        case Icon::Comment:
        case Icon::Chat:
            outlineRound(Rect{X(0.1f), Y(0.12f), s * 0.8f, s * 0.6f}, s * 0.18f, thick, c);
            L(0.3f, 0.72f, 0.24f, 0.9f); L(0.24f, 0.9f, 0.46f, 0.72f);
            if (ic == Icon::Chat) { L(0.28f, 0.34f, 0.72f, 0.34f); L(0.28f, 0.5f, 0.56f, 0.5f); }
            break;
        case Icon::Send:
            L(0.1f, 0.45f, 0.92f, 0.12f); L(0.92f, 0.12f, 0.62f, 0.9f); L(0.62f, 0.9f, 0.45f, 0.58f);
            L(0.45f, 0.58f, 0.1f, 0.45f); L(0.45f, 0.58f, 0.92f, 0.12f);
            break;
        case Icon::Bookmark:
            L(0.28f, 0.12f, 0.72f, 0.12f); L(0.72f, 0.12f, 0.72f, 0.88f); L(0.72f, 0.88f, 0.5f, 0.68f);
            L(0.5f, 0.68f, 0.28f, 0.88f); L(0.28f, 0.88f, 0.28f, 0.12f);
            break;
        case Icon::BookmarkFilled:
            fillRect(Rect{X(0.28f), Y(0.12f), s * 0.44f, s * 0.56f}, c);
            triangle(X(0.28f), Y(0.68f), X(0.28f), Y(0.88f), X(0.5f), Y(0.68f), c);
            triangle(X(0.72f), Y(0.68f), X(0.72f), Y(0.88f), X(0.5f), Y(0.68f), c);
            break;
        case Icon::Back:
            L(0.88f, 0.5f, 0.15f, 0.5f); L(0.42f, 0.22f, 0.15f, 0.5f); L(0.15f, 0.5f, 0.42f, 0.78f);
            break;
        case Icon::Gear:
            ring(X(0.5f), Y(0.5f), s * 0.26f, thick, c); ring(X(0.5f), Y(0.5f), s * 0.09f, thick, c);
            for (int i = 0; i < 8; ++i) {
                float a = static_cast<float>(i) * 3.14159265f / 4.f;
                L(0.5f + 0.3f * std::cos(a), 0.5f + 0.3f * std::sin(a), 0.5f + 0.42f * std::cos(a), 0.5f + 0.42f * std::sin(a));
            }
            break;
        case Icon::Dots:
            circle(X(0.5f), Y(0.2f), s * 0.07f, c); circle(X(0.5f), Y(0.5f), s * 0.07f, c); circle(X(0.5f), Y(0.8f), s * 0.07f, c);
            break;
        case Icon::Close:
            L(0.22f, 0.22f, 0.78f, 0.78f); L(0.78f, 0.22f, 0.22f, 0.78f);
            break;
        case Icon::Check:
            L(0.15f, 0.55f, 0.4f, 0.78f); L(0.4f, 0.78f, 0.86f, 0.24f);
            break;
        case Icon::Lock:
            fillRound(Rect{X(0.2f), Y(0.45f), s * 0.6f, s * 0.42f}, s * 0.08f, c);
            arc(X(0.5f), Y(0.45f), s * 0.2f, thick, 180, 360, c);
            break;
        case Icon::Pin:
            circle(X(0.5f), Y(0.34f), s * 0.2f, c); L(0.5f, 0.5f, 0.5f, 0.92f);
            break;
        case Icon::Board:
            outlineRound(Rect{X(0.12f), Y(0.14f), s * 0.76f, s * 0.7f}, s * 0.08f, thick, c);
            L(0.28f, 0.38f, 0.72f, 0.38f); L(0.28f, 0.54f, 0.72f, 0.54f); L(0.28f, 0.7f, 0.55f, 0.7f);
            break;
        case Icon::Image:
            outlineRound(Rect{X(0.1f), Y(0.16f), s * 0.8f, s * 0.68f}, s * 0.08f, thick, c);
            circle(X(0.32f), Y(0.36f), s * 0.06f, c); L(0.14f, 0.78f, 0.4f, 0.54f); L(0.4f, 0.54f, 0.62f, 0.72f); L(0.62f, 0.72f, 0.72f, 0.62f); L(0.72f, 0.62f, 0.88f, 0.78f);
            break;
        case Icon::Calendar:
            outlineRound(Rect{X(0.12f), Y(0.18f), s * 0.76f, s * 0.7f}, s * 0.08f, thick, c);
            L(0.12f, 0.38f, 0.88f, 0.38f); L(0.32f, 0.1f, 0.32f, 0.26f); L(0.68f, 0.1f, 0.68f, 0.26f);
            break;
    }
}
