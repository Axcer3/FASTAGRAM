#pragma once
#include <string>
using namespace std;

class BotService {
public:
    string reply(const string& userText);

private:
    int turn_ = 0;
};   