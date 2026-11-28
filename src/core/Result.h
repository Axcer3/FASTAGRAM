#pragma once
#include <string>
#include <utility>

// Outcome of an operation that can fail with a user-readable reason.
// Services return a Result instead of throwing, so screens can show the message.
class Result {
public:
    static Result success(std::string msg = "") { return Result(true, std::move(msg)); }
    static Result failure(std::string msg) { return Result(false, std::move(msg)); }

    bool ok() const { return ok_; }
    const std::string& message() const { return message_; }
    explicit operator bool() const { return ok_; }  // if (result) { ... }

private:
    Result(bool ok, std::string msg) : ok_(ok), message_(std::move(msg)) {}
    bool ok_;
    std::string message_;
};
