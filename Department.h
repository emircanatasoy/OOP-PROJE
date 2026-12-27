// Gorev sorumlusu: Fatih Simsek
// Tarih: 27.12.2026
// Gorev: Ders kaydi, ders birakma ve kredi kontrolu
// Ilk taslak: ChatGPT
#ifndef DEPARTMENT_H
#define DEPARTMENT_H
#include <string>
#include <vector>
class User;
class Course;
class Instructor;
class Student;
class Department {
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;
public:
    explicit Department(std::string n) : name(n) {}
    ~Department();
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;
    void addUser(User* u);
    void addCourse(Course* c);
    User* login(std::string user, std::string pass) const;
    Course* findCourse(int courseID) const;
    Course* ownCourse(int id, const Instructor* teacher) const;
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;
    void listCourses(const Instructor* teacher = nullptr) const;
    void listGrades(int id) const;
};
#endif
