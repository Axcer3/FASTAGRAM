#include <filesystem>
#include <iostream>

#include "app/Application.h"

int main(int argc, char** argv) {
    // Everything (data, resources) is found relative to the program, so the folder can be moved or copied.
    std::filesystem::path exe = argc > 0 ? std::filesystem::absolute(argv[0]) : std::filesystem::current_path();
    std::string dir = exe.parent_path().string();
    try {
        Application app(dir);
        return app.run();
    } catch (const std::exception& e) {
        std::cerr << "FASTagram stopped: " << e.what() << "\n";
        return 1;
    }
}
