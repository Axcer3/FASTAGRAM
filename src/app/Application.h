#pragma once
#include <string>

// The top layer: owns the window and the main loop, wires services to the screen stack,
// and handles the desktop features (T1-T5): shortcuts, remembered window size, usage reminders.
class Application {
public:
    explicit Application(std::string programDir);

    int run();

private:
    std::string findAsset(const std::string& relative) const;

    std::string programDir_;
};
