#ifndef MANAGER_H
#define MANAGER_H

#include "student.h"
#include <unordered_map>
#include <vector>
#include <string>

struct Stats {
    size_t count = 0;
    double average = 0.0;
    double highest = 0.0;
    double lowest = 0.0;
    int    buckets[5] = {0, 0, 0, 0, 0};   /* <60, 60-69, 70-79, 80-89, 90-100 */
};

class StudentManager {
public:
    bool   add(const Student& s);            /* id 重复返回 false */
    bool   remove(int id);
    const Student* find_by_id(int id) const;
    std::vector<Student> find_by_name(const std::string& name) const;
    void   sort_by_score(bool desc = true);
    void   sort_by_id();
    Stats  statistics() const;
    const std::vector<Student>& all() const { return data_; }
    void   clear() { data_.clear(); index_.clear(); }

private:
    void rebuild_index();
    std::vector<Student>            data_;
    std::unordered_map<int, size_t> index_;
};

#endif /* MANAGER_H */
