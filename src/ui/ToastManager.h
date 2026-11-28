#pragma once
#include <string>
#include <vector>

#include "ui/Navigator.h"
#include "ui/Rect.h"

// Short messages that fade away on their own (T4).
class ToastManager {
public:
    void show(const std::string& message, ToastKind kind);
    void update(float dt);
    void draw(const Rect& column, float bottomOffset) const;
    std::size_t count() const { return toasts_.size(); }
    const std::string& lastMessage() const { return last_; }

private:
    struct Toast {
        std::string text;
        ToastKind kind;
        float ttl;
    };
    std::vector<Toast> toasts_;
    std::string last_;
};
