#include "storage.h"
#include <fstream>
#include <sstream>

LoadResult load_csv(const std::string& path, StudentManager& mgr)
{
    LoadResult r;
    std::ifstream in(path);
    if (!in.is_open()) { r.error = "cannot open " + path; return r; }
    std::string line;
    bool first = true;
    size_t lineno = 0;
    while (std::getline(in, line)) {
        ++lineno;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (first) { first = false; continue; }       /* 表头 */
        if (line.empty()) continue;
        Student s;
        if (Student::from_csv(line, s) && mgr.add(s)) ++r.ok;
        else ++r.skipped;
    }
    return r;
}

bool save_csv(const std::string& path, const StudentManager& mgr)
{
    std::ofstream out(path);
    if (!out.is_open()) return false;
    out << "id,name,gender,age,major,score\n";
    for (const auto& s : mgr.all()) out << s.to_csv() << '\n';
    return static_cast<bool>(out);
}
