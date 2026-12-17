#include "manager.h"
#include "storage.h"
#include "student.h"
#include <iostream>
#include <iomanip>
#include <string>

static void usage()
{
    std::cout << "usage:\n"
              << "  sms import <csv> | export <csv> | list | stat\n"
              << "  sms add <id> <name> <gender> <age> <major> <score>\n"
              << "  sms find <id|name> | remove <id> | sort <score|id>\n";
}

static void print(const Student& s)
{
    std::cout << std::left << std::setw(10) << s.id()
              << std::setw(12) << s.name() << std::setw(6) << s.gender()
              << std::setw(5) << s.age() << std::setw(14) << s.major()
              << std::fixed << std::setprecision(1) << s.score() << '\n';
}

static void load_sample(StudentManager& mgr)
{
    /* 兼容从仓库根目录或子目录两种工作目录启动 */
    for (const char* p : {"data/students.csv", "student-management/data/students.csv"}) {
        LoadResult lr = load_csv(p, mgr);
        if (lr.error.empty()) return;
    }
    std::cerr << "note: sample data not found, use 'sms import <csv>'\n";
}

int main(int argc, char** argv)
{
    StudentManager mgr;
    load_sample(mgr);

    if (argc < 2) { usage(); return 0; }
    std::string cmd = argv[1];
    try {
        if (cmd == "import" && argc >= 3) {
            LoadResult lr = load_csv(argv[2], mgr);
            std::cout << "loaded " << lr.ok << ", skipped " << lr.skipped << '\n';
        } else if (cmd == "export" && argc >= 3) {
            std::cout << (save_csv(argv[2], mgr) ? "saved\n" : "save failed\n");
        } else if (cmd == "list") {
            for (const auto& s : mgr.all()) print(s);
        } else if (cmd == "stat") {
            Stats st = mgr.statistics();
            std::cout << "count=" << st.count << " average=" << std::fixed
                      << std::setprecision(2) << st.average
                      << " highest=" << st.highest << " lowest=" << st.lowest << '\n';
            const char* labels[5] = {"<60", "60-69", "70-79", "80-89", "90-100"};
            for (int i = 0; i < 5; ++i) std::cout << labels[i] << ": " << st.buckets[i] << '\n';
        } else if (cmd == "add" && argc >= 8) {
            Student s(std::stoi(argv[2]), argv[3], argv[4], std::stoi(argv[5]),
                      argv[6], std::stod(argv[7]));
            std::cout << (mgr.add(s) ? "added\n" : "duplicate id\n");
        } else if (cmd == "remove" && argc >= 3) {
            std::cout << (mgr.remove(std::stoi(argv[2])) ? "removed\n" : "not found\n");
        } else if (cmd == "find" && argc >= 3) {
            try {
                int id = std::stoi(argv[2]);
                const Student* p = mgr.find_by_id(id);
                if (p) print(*p); else std::cout << "not found\n";
            } catch (...) {
                for (const auto& s : mgr.find_by_name(argv[2])) print(s);
            }
        } else if (cmd == "sort" && argc >= 3) {
            if (std::string(argv[2]) == "score") mgr.sort_by_score();
            else mgr.sort_by_id();
            for (const auto& s : mgr.all()) print(s);
        } else {
            usage();
        }
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
