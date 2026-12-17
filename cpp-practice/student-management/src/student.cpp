#include "student.h"
#include <sstream>
#include <vector>
#include <cstdlib>

Student::Student(int id, std::string name, std::string gender, int age,
                 std::string major, double score)
    : id_(id), name_(std::move(name)), gender_(std::move(gender)),
      major_(std::move(major)), age_(age), score_(score) {}

static std::vector<std::string> split(const std::string& line, char sep)
{
    std::vector<std::string> out;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, sep)) out.push_back(item);
    return out;
}

std::string Student::to_csv() const
{
    std::ostringstream os;
    os << id_ << ',' << name_ << ',' << gender_ << ',' << age_
       << ',' << major_ << ',' << score_;
    return os.str();
}

bool Student::from_csv(const std::string& line, Student& out)
{
    auto f = split(line, ',');
    if (f.size() != 6) return false;
    try {
        int id = std::stoi(f[0]);
        int age = std::stoi(f[3]);
        double score = std::stod(f[5]);
        if (score < 0.0 || score > 100.0 || age <= 0) return false;
        out = Student(id, f[1], f[2], age, f[4], score);
        return true;
    } catch (...) {
        return false;
    }
}
