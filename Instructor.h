// Gorev sorumlusu: Emircan Atasoy
// Tarih: 27.12.2026
// Gorev: Kullanici ve menu islemleri
// Ilk taslak: ChatGPT
#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H
#include <string>
#include "User.h"

class Instructor : public User {
    std::string title;
public:
    Instructor(int id, std::string n, std::string u, std::string p, std::string t);
    std::string getRole() const override { return "Instructor"; }
    void showMenu(Department& dept) override;
    void printProperties() const override;
};
#endif
