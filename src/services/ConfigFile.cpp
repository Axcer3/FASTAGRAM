#include "services/ConfigFile.h"

#include <filesystem>
#include <fstream>

#include "core/TextUtil.h"

void ConfigFile::load() {
    values_.clear();
    std::ifstream f(path_);
    std::string line;
    while (std::getline(f, line)) {
        line = TextUtil::trim(line);
        if (line.empty() || line[0] == '#') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        values_[TextUtil::trim(line.substr(0, eq))] = TextUtil::trim(line.substr(eq + 1));
    }
}

bool ConfigFile::save() const {
    std::error_code ec;
    std::filesystem::path p(path_);
    if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path(), ec);
    std::ofstream f(path_, std::ios::trunc);
    if (!f) return false;
    f << "# FASTagram settings\n";
    for (const auto& kv : values_) f << kv.first << '=' << kv.second << '\n';
    return true;
}

std::string ConfigFile::get(const std::string& key, const std::string& fallback) const {
    auto it = values_.find(key);
    return it == values_.end() ? fallback : it->second;
}

int ConfigFile::getInt(const std::string& key, int fallback) const {
    auto it = values_.find(key);
    if (it == values_.end()) return fallback;
    try {
        return std::stoi(it->second);
    } catch (...) {
        return fallback;
    }
}

bool ConfigFile::getBool(const std::string& key, bool fallback) const {
    auto it = values_.find(key);
    if (it == values_.end()) return fallback;
    return it->second == "1" || it->second == "true";
}

ConfigFile& ConfigFile::set(const std::string& key, const std::string& value) {
    values_[key] = value;
    return *this;
}

ConfigFile& ConfigFile::set(const std::string& key, int value) { return set(key, std::to_string(value)); }

ConfigFile& ConfigFile::set(const std::string& key, bool value) { return set(key, std::string(value ? "1" : "0")); }
