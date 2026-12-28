// Gorev sorumlusu: Henuz belirlenmedi
// Tarih: 27.12.2026
// Gorev: Ders durumu, kayit ve not islemlerinin koordinasyonu
#ifndef COURSE_H
#define COURSE_H
#include <string>
#include <vector>
#include "Enrollment.h"
class Instructor;
class GradingPolicy;
enum class CourseStatus { Open, Grading, Finalized };
class Course {
    int courseID;
    std::string name;
    int credits, capacity;
    CourseStatus status = CourseStatus::Open;
    Instructor* instructor;
    std::vector<Assessment*> assessments;
    std::vector<Enrollment> enrollments;
    GradingPolicy* policy;
    void requireStatus(CourseStatus expected) const;
    void printHeader() const;
public:
    Course(int id, std::string n, int cr, int cap, Instructor* teacher);
    ~Course();
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;
    int getID() const { return courseID; }
    int getCredits() const { return credits; }
    CourseStatus getStatus() const { return status; }
    Instructor* getInstructor() const { return instructor; }
    double totalWeight() const;
    const Enrollment* findEnrollment(int id) const;
    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);
    void enroll(Student* s);
    void drop(int studentID);
    void startGrading();
    void enterScore(int studentID, int index, double score);
    void finalizeGrades();
    void printGradeList() const;
    void printStudent(int id) const;
    void printProperties() const;
    void printAssessments() const;
};
#endif
