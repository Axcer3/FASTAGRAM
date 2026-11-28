#include "ui/widgets/RichText.h"

#include <cctype>

#include "core/TextUtil.h"
#include "ui/Gfx.h"

namespace {
std::string linkOf(const std::string& word) {
    if (word.size() < 2 || (word[0] != '#' && word[0] != '@')) return "";
    std::string out(1, word[0]);
    for (std::size_t i = 1; i < word.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(word[i]);
        if (std::isalnum(c) || c == '_') out += static_cast<char>(c);
        else break;
    }
    return out.size() > 1 ? out : "";
}
}  // namespace

std::vector<RichText::Word> RichText::layout(const std::string& text, float width, float size) {
    std::vector<Word> words;
    float lh = Gfx::lineHeight(size);
    float space = Gfx::textWidth(" ", size);
    float x = 0, y = 0;
    for (const std::string& para : TextUtil::split(text, '\n')) {
        for (const std::string& raw : TextUtil::split(para, ' ')) {
            if (raw.empty()) continue;
            std::string word = Gfx::ellipsize(raw, size, width);
            float w = Gfx::textWidth(word, size);
            if (x > 0 && x + w > width) {
                x = 0;
                y += lh;
            }
            words.push_back(Word{word, linkOf(word), x, y, w});
            x += w + space;
        }
        x = 0;
        y += lh;
    }
    if (!words.empty() || !text.empty()) words.push_back(Word{"", "", 0, y, 0});  // sentinel carrying the final y
    return words;
}

float RichText::height(const std::string& text, float width, float size) {
    if (text.empty()) return 0;
    auto words = layout(text, width, size);
    return words.empty() ? 0 : words.back().y;
}

void RichText::draw(const std::string& text, float x, float y, float width, float size, Rgba color, Rgba linkColor) {
    for (const auto& w : layout(text, width, size))
        if (!w.text.empty()) Gfx::text(w.text, x + w.x, y + w.y, size, w.link.empty() ? color : linkColor);
}

std::string RichText::linkAt(const std::string& text, float x, float y, float width, float size, float px, float py) {
    float lh = Gfx::lineHeight(size);
    for (const auto& w : layout(text, width, size))
        if (!w.link.empty() && px >= x + w.x && px <= x + w.x + w.w && py >= y + w.y && py <= y + w.y + lh) return w.link;
    return "";
}
