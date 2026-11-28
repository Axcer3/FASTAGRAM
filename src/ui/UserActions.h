#pragma once
#include "ui/AppContext.h"

// Menu for another person's profile: message, mute, restrict, block, report (R4).
class UserActions {
public:
    static void menu(AppContext& ctx, int userId);

private:
    static void toastResult(AppContext& ctx, const Result& r);
};
