#include "services/TextLog.h"

#include <filesystem>
#include <fstream>

void TextLog::append(const std::string& line) const {
    std::error_code ec;
    std::filesystem::path p(path_);
    if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path(), ec);
    std::ofstream f(path_, std::ios::app);
    if (f) f << line << '\n';
}

std::vector<std::string> TextLog::lines() const {
    std::vector<std::string> out;
    std::ifstream f(path_);
    std::string line;
    while (std::getline(f, line))
        if (!line.empty()) out.push_back(line);
    return out;
}

std::vector<std::string> TextLog::tail(std::size_t n) const {
    std::vector<std::string> all = lines();
    if (all.size() <= n) return all;
    return std::vector<std::string>(all.end() - static_cast<long>(n), all.end());
}
