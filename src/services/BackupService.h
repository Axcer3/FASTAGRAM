#pragma once
#include <string>
#include <vector>

#include "core/Result.h"

class Services;

// Backup and restore of the whole data folder (D4).
class BackupService {
public:
    explicit BackupService(Services& s) : s_(s) {}

    Result backup();                               // copies every data file into backups/<stamp>/
    std::vector<std::string> list() const;         // newest first
    Result restore(const std::string& name);       // copies a backup over the live files and reloads

private:
    Services& s_;
};
