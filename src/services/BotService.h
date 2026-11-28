#pragma once
#include <string>

// The "practice partner" (M6): keyword-driven replies for rehearsing conversations.
class BotService {
public:
    std::string reply(const std::string& userText);

private:
    int turn_ = 0;
};
