// Gorev sorumlusu: Fatih Simsek
// Tarih: 27.12.2026
// Gorev: Ders kaydi, ders birakma ve kredi kontrolu
// Ilk taslak: ChatGPT
#include "Student.h"
#include "Menu.h"
#include "Course.h"
#include "Department.h"
#include <stdexcept>
using namespace std;

#include <iostream>
Student::Student(int id, string n, string u, string p, int limit)
    : User(id,n,u,p), maxCredits(limit) {}

void Student::printProperties() const {
    cout << getName() << " (" << getRole() << ") | " << "Kredi siniri: " << maxCredits << endl;
}

// Hatali giristen sonra oturumu kapatmadan menuye don.
void Student::showMenu(Department& dept) {
    Menu menu("Ogrenci", {"Dersleri listele", "Derse kaydol", "Dersi birak", "Derslerim ve notlarim", "Oturumu kapat"});
    while (cin) {
        try {
            int op = menu.choose();
            if (op == 5) return;
            if (op == 1) dept.listCourses();
            if (op == 2 || op == 3) {
                int id = Menu::read<int>("Ders kodu: ");
                if (op == 2) {
                    dept.enroll(this, id);
                    cout << id << " dersine kaydoldunuz." << endl;
                } else {
                    dept.findCourse(id)->drop(getID());
                    cout << "Ders birakildi." << endl;
                }
            }
            if (op == 4) dept.listGrades(getID());
            cout << "Toplam kredi: " << dept.totalCredits(getID()) << "/" << maxCredits << endl;
        } catch (const exception& e) {
            cout << "Hata: " << e.what() << endl;
        }
    }
}
