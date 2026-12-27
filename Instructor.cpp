// Gorev sorumlusu: Emircan Atasoy
// Tarih: 27.12.2026
// Gorev: Kullanici ve menu islemleri
// Ilk taslak: ChatGPT
#include "Instructor.h"
#include "Menu.h"
#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <stdexcept>
using namespace std;

#include <iostream>
Instructor::Instructor(int id, string n, string u, string p, std::string t)
    : User(id,n,u,p), title(t) {}

void Instructor::printProperties() const {
    cout << getName() << " (" << getRole() << ") | " << "Unvan: " << title << endl;
}

// Hatali giristen sonra oturumu kapatmadan menuye don.
void Instructor::showMenu(Department& dept) {
    Menu menu("Ogretim elemani", {"Derslerim", "Degerlendirme ekle", "Politika degistir", "Not girisini baslat",
        "Not gir", "Notlari kesinlestir", "Not listesi", "Oturumu kapat"});
    while (cin) {
        try {
            int op = menu.choose();
            if (op == 8) return;
            if (op == 1) {
                dept.listCourses(this);
                continue;
            }
            // Tum islemlerden once dersin ogretim elemanini denetle.
            Course* c = dept.ownCourse(Menu::read<int>("Ders kodu: "), this);
            if (op == 2) {
                c->printAssessments();
                Menu type("Tur", {"Sinav", "Odev", "Proje"});
                int t = type.choose();
                string name = Menu::readLine("Ad: ");
                double w = Menu::read<double>("Agirlik (%): ");
                if (t == 1) c->addAssessment(new Exam(name,w,Menu::read<double>("Baraj: ")));
                if (t == 2) c->addAssessment(new Homework(name,w,Menu::read<double>("Ust sinir: ")));
                if (t == 3) c->addAssessment(new Project(name,w,Menu::read<double>("Bonus siniri: ")));
            } else if (op == 3) {
                Menu policy("Politika", {"Harf", "YT/YZ"});
                if (policy.choose() == 1) c->setPolicy(new LetterGrading());
                else c->setPolicy(new PassFailGrading());
            } else if (op == 4) c->startGrading();
            else if (op == 5) {
                c->printAssessments();
                int id = Menu::read<int>("Ogrenci no: ");
                int order = Menu::read<int>("Degerlendirme sirasi: ");
                if (order < 1) throw invalid_argument("Sira 1'den baslar.");
                double score = Menu::read<double>("Not: ");
                c->enterScore(id, order-1, score);
            } else if (op == 6) c->finalizeGrades();
            else c->printGradeList();
            if (op != 7) cout << "Islem tamamlandi." << endl;
        } catch (const exception& e) {
            cout << "Hata: " << e.what() << endl;
        }
    }
}
