#pragma once
#include <stdexcept>
#include <string>

// Raised when a binary data file is damaged: wrong magic text, unsupported
// version, or a record that is cut short. The startup code catches it in one
// place and reports it (D3). Records read before the damage are kept.
class DataFileError : public std::runtime_error {
public:
    DataFileError(const std::string& file, const std::string& reason)
        : std::runtime_error(file + ": " + reason), file_(file) {}
    const std::string& file() const { return file_; }

private:
    std::string file_;
};
