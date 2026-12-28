// Görev sorumlusu: Ege Payoglu
// Tarih: 27.12.2026
#ifndef ENROLLMENT_H
#define ENROLLMENT_H
#include <string>
#include <vector>
class Student;
class Assessment;
class Enrollment {
    Student* student;
    std::vector<double> scores;
    double average = 0;
    std::string letterGrade = "-";
public:
    explicit Enrollment(Student* s);
    int getID() const;
    Student* getStudent() const { return student; }
    void addSlot();
    void setScore(int index, double score);
    double calculateAverage(const std::vector<Assessment*>& assessments);
    bool passedAll(const std::vector<Assessment*>& assessments) const;
    void setLetterGrade(std::string g) { letterGrade = g; }
    double getAverage() const { return average; }
    std::string getLetterGrade() const { return letterGrade; }
    void print(bool finalized) const;
};
#endif
