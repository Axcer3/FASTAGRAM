#pragma once
#include <string>
#include <vector>

class Services;

// Runs once at start-up (D3): creates folders, loads every file, repairs broken
// references and seeds sample data on a fresh install. Returns what it found.
class StartupChecker {
public:
    explicit StartupChecker(Services& s) : s_(s) {}

    std::vector<std::string> run();

private:
    int repairReferences(std::vector<std::string>& report);
    Services& s_;
};
