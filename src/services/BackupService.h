#pragma once
#include <string>
#include <vector>

#include "core/Result.h"
using namespace std;
class Services;

// Backup and restore of the whole data folder (D4).
class BackupService {
public:
    explicit BackupService(Services& s) : s_(s) {}

    Result backup();                               // copies every data file into backups/<stamp>/
    vector<std::string> list() const;         // newest first
    Result restore(const string& name);       // copies a backup over the live files and reloads

private:
    Services& s_;
};
