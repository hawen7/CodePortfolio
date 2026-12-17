#ifndef STUDENT_H
#define STUDENT_H

#include <cstdint>
#include <string>

class Student {
public:
    Student() = default;
    Student(int id, std::string name, std::string gender, int age,
            std::string major, double score);

    int          id()    const { return id_; }
    const std::string& name()   const { return name_; }
    const std::string& gender() const { return gender_; }
    int          age()   const { return age_; }
    const std::string& major()  const { return major_; }
    double       score() const { return score_; }
    void set_score(double s) { score_ = s; }

    std::string to_csv() const;
    static bool from_csv(const std::string& line, Student& out);

private:
    int         id_ = 0;
    std::string name_, gender_, major_;
    int         age_ = 0;
    double      score_ = 0.0;
};

#endif /* STUDENT_H */
