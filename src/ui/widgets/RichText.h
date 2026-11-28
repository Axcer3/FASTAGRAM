#pragma once
#include <string>
#include <vector>

#include "core/Theme.h"

// Wrapped text in which #hashtags and @mentions are drawn as clickable links (bonus B8-style
// inline links). Stateless: every call lays the text out again for the given width.
class RichText {
public:
    static float height(const std::string& text, float width, float size);
    static void draw(const std::string& text, float x, float y, float width, float size, Rgba color, Rgba linkColor);
    // Returns "#tag" or "@name" when the point (px, py) is over such a word, otherwise "".
    static std::string linkAt(const std::string& text, float x, float y, float width, float size, float px, float py);

private:
    struct Word {
        std::string text;
        std::string link;
        float x, y, w;
    };
    static std::vector<Word> layout(const std::string& text, float width, float size);
};
