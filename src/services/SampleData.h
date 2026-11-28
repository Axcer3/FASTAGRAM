#pragma once

class Services;

// Fills an empty installation with a few accounts, posts and conversations so the
// application is usable on first start. Every sample account uses the password "password1".
class SampleData {
public:
    static void seed(Services& s);
};
