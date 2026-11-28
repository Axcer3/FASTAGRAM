#pragma once
#include <map>
#include <string>

// config.txt: simple key=value settings (window size, last user, ...).
class ConfigFile {
public:
    explicit ConfigFile(std::string path) : path_(std::move(path)) {}

    void load();
    bool save() const;

    std::string get(const std::string& key, const std::string& fallback = "") const;
    int getInt(const std::string& key, int fallback) const;
    bool getBool(const std::string& key, bool fallback) const;

    ConfigFile& set(const std::string& key, const std::string& value);  // chainable
    ConfigFile& set(const std::string& key, int value);
    ConfigFile& set(const std::string& key, bool value);

private:
    std::string path_;
    std::map<std::string, std::string> values_;
};
