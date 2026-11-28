#pragma once
#include <string>
#include <vector>

// Base class for the plain-text, append-only files (activity.log, reports.txt).
class TextLog {
public:
    explicit TextLog(std::string path) : path_(std::move(path)) {}
    virtual ~TextLog() = default;

    void append(const std::string& line) const;
    std::vector<std::string> lines() const;
    std::vector<std::string> tail(std::size_t n) const;
    const std::string& path() const { return path_; }

private:
    std::string path_;
};
