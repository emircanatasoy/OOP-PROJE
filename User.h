// Gorev sorumlusu: Emircan Atasoy
// Tarih: 27.12.2026
// Gorev: Kullanici ve menu islemleri
// Ilk taslak: ChatGPT
#ifndef USER_H
#define USER_H
#include <string>
class Department;
class User {
    int userID;
    std::string name, username, password;
public:
    User(int id, std::string n, std::string u, std::string p);
    virtual ~User() = default;
    int getID() const { return userID; }
    std::string getName() const { return name; }
    std::string getUsername() const { return username; }
    bool checkAccount(std::string user, std::string pass) const;
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;
};
#endif
