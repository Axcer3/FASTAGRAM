#pragma once
#include <string>
#include <utility>
using namespace std;


class Result {
public:
    static Result success(string msg = "") { return Result(true, move(msg)); }
    static Result failure(string msg) { return Result(false, move(msg)); }

    bool ok() const { return ok_; }
    const string& message() const { return message_; }
    explicit operator bool() const { return ok_; }  // if (result) { ... }

private:
    Result(bool ok, string msg) : ok_(ok), message_(move(msg)) {}
    bool ok_;
    string message_;
};
