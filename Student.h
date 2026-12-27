// Gorev sorumlusu: Fatih Simsek
// Tarih: 27.12.2026
// Gorev: Ders kaydi, ders birakma ve kredi kontrolu
// Ilk taslak: ChatGPT
#ifndef STUDENT_H
#define STUDENT_H
#include <string>
#include "User.h"

class Student : public User {
    friend class Course;
    int maxCredits;
    int currentCredits = 0;
public:
    int getMaxCredits() const { return maxCredits; }
    int getCredits() const { return currentCredits; }
    Student(int id, std::string n, std::string u, std::string p, int limit);
    std::string getRole() const override { return "Student"; }
    void showMenu(Department& dept) override;
    void printProperties() const override;
};
#endif
