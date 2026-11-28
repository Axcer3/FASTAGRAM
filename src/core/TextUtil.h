#pragma once
#include <string>
#include <vector>

// Small string helpers shared by every layer.
class TextUtil {
public:
    static std::string trim(const std::string& s);
    static std::string lower(const std::string& s);
    static std::vector<std::string> split(const std::string& s, char delim);
    static std::string join(const std::vector<std::string>& parts, const std::string& sep);
    static bool startsWith(const std::string& s, const std::string& prefix);
    static bool containsNoCase(const std::string& haystack, const std::string& needle);
    static std::string truncate(const std::string& s, std::size_t maxChars);

    static std::vector<std::string> hashtags(const std::string& text);  // lower-case, no '#'
    static std::vector<std::string> mentions(const std::string& text);  // lower-case, no '@'
    static bool isValidUsername(const std::string& name);

    static void popLastChar(std::string& s);  // removes one UTF-8 character
    static std::string codepointToUtf8(int codepoint);
};
