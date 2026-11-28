#pragma once
#include "core/Result.h"

class Services;

// Writes a readable summary of one account to export_<username>.txt (D5).
class ExportService {
public:
    explicit ExportService(Services& s) : s_(s) {}

    Result exportSummary(int userId);

private:
    Services& s_;
};
