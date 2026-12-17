#ifndef STORAGE_H
#define STORAGE_H

#include "manager.h"
#include <string>

struct LoadResult {
    size_t ok = 0;
    size_t skipped = 0;
    std::string error;
};

LoadResult load_csv(const std::string& path, StudentManager& mgr);
bool       save_csv(const std::string& path, const StudentManager& mgr);

#endif /* STORAGE_H */
