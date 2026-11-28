#pragma once
#include <string>
#include <vector>

#include "core/Filter.h"
#include "core/Theme.h"
#include "ui/InputState.h"
#include "ui/Rect.h"

enum class Icon {
    Home, Search, Plus, Bell, User, Heart, HeartFilled, Comment, Send, Bookmark, BookmarkFilled,
    Back, Chat, Gear, Dots, Close, Check, Lock, Pin, Board, Image, Calendar
};

enum class Align { Left, Center, Right };

// The only place (with ImageCache and InputState) that calls raylib. Everything
// else draws through these static helpers, so the rest of the UI stays library-agnostic.
class Gfx {
public:
    // --- window ----------------------------------------------------------------
    static void createWindow(int w, int h, const std::string& title, int minW, int minH);
    static void closeWindow();
    static bool shouldClose();
    static void beginFrame(Rgba background);
    static void endFrame();
    static int width();
    static int height();
    static float dt();
    static double time();
    static void toggleFullscreen();
    static bool isFullscreen();
    static void setWindowIcon();
    static void loadFont(const std::string& path);
    static void setCursor(Cursor c);                 // arrow, hand (clickable) or text beam  // optional TTF; falls back to the built-in font

    // --- shapes ----------------------------------------------------------------
    static void fillRect(const Rect& r, Rgba c);
    static void fillRound(const Rect& r, float radius, Rgba c);
    static void outlineRound(const Rect& r, float radius, float thick, Rgba c);
    static void line(float x1, float y1, float x2, float y2, float thick, Rgba c);
    static void circle(float cx, float cy, float r, Rgba c);
    static void ring(float cx, float cy, float r, float thick, Rgba c);
    static void arc(float cx, float cy, float r, float thick, float startDeg, float endDeg, Rgba c);
    static void triangle(float x1, float y1, float x2, float y2, float x3, float y3, Rgba c);
    static void clip(const Rect& r);
    static void unclip();

    // --- text ------------------------------------------------------------------
    static float textWidth(const std::string& s, float size);
    static float lineHeight(float size) { return size * 1.3f; }
    static void text(const std::string& s, float x, float y, float size, Rgba c, bool bold = false);
    static void textIn(const Rect& r, const std::string& s, float size, Rgba c, Align a = Align::Left, bool bold = false);
    static std::vector<std::string> wrap(const std::string& s, float size, float maxWidth);
    static std::string ellipsize(const std::string& s, float size, float maxWidth);

    // --- composite pieces ------------------------------------------------------
    static void avatar(float cx, float cy, float radius, int seed, const std::string& label);
    static void picture(const std::string& ref, const Rect& r, const FilterStack& filters = FilterStack());
    static std::string iconName(Icon icon);          // words for tooltips
    static void icon(Icon icon, const Rect& r, Rgba c, float thick = 2.f);
    static void badge(float cx, float cy, int count, Rgba bg);
};
