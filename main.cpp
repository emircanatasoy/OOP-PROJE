// Gorev sorumlusu: Emircan Atasoy
// Tarih: 27.12.2026
// Gorev: Kullanici ve menu islemleri
// Ilk taslak: ChatGPT
#include <iostream>
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Department.h"
#include "Menu.h"
#include "Exam.h"
#include "Project.h"
#include "Homework.h"
#include "PassFailGrading.h"
using namespace std;

int main() {
    Department dept("Bilgisayar Muhendisligi");
    Instructor* a = new Instructor(1,"Elif Aras","earas","12345","Dr.");
    Instructor* b = new Instructor(2,"Can Eren","ceren","12345","Doc. Dr.");
    dept.addUser(a);
    dept.addUser(b);
    Student* ali = new Student(1001,"Ali Kaya","akaya","12345",10);
    dept.addUser(ali);
    dept.addUser(new Student(1002,"Ayse Demir","ademir","12345",12));
    dept.addUser(new Student(1003,"Ece Yilmaz","eyilmaz","12345",8));
    dept.addUser(new Student(1004,"Bora Ak","bak","12345",6));
    dept.addUser(new Student(1005,"Selin Koc","skoc","12345",10));

    Course* oop = new Course(101,"Nesne Tabanli Programlama I",4,2,a);
    dept.addCourse(oop);
    oop->addAssessment(new Exam("Vize",30));
    oop->addAssessment(new Homework("Odev",20,10));
    oop->addAssessment(new Exam("Final",50,40));

    Course* data = new Course(102,"Veri Yapilari",5,4,a);
    dept.addCourse(data);
    data->addAssessment(new Exam("Vize",25));
    data->addAssessment(new Project("Proje",35,10));
    data->addAssessment(new Exam("Final",40));

    Course* lab = new Course(103,"Programlama Laboratuvari",2,5,b);
    dept.addCourse(lab);
    lab->setPolicy(new PassFailGrading());
    lab->addAssessment(new Homework("Deney 1",25,20));
    lab->addAssessment(new Homework("Deney 2",25,20));
    lab->addAssessment(new Project("Proje",50,5));

    // Kalan %20'yi ogretim elemani menuden ekleyebilir.
    Course* math = new Course(104,"Ayrik Matematik",3,4,b);
    dept.addCourse(math);
    math->addAssessment(new Exam("Vize",30));
    math->addAssessment(new Homework("Odev",10,10));
    math->addAssessment(new Exam("Final",40,35));
    dept.enroll(ali,102);

    Menu mainMenu("Ders Kayit ve Not Sistemi", {"Giris yap","Dersleri listele","Cikis"});
    while (cin) {
        try {
            int op = mainMenu.choose();
            if (op == 3) break;
            if (op == 2) dept.listCourses();
            else {
                string user = Menu::readLine("Kullanici adi: ");
                string pass = Menu::readLine("Sifre: ");
                User* account = dept.login(user,pass);
                account->printProperties();
                account->showMenu(dept);
            }
        } catch (const exception& e) {
            cout << "Hata: " << e.what() << endl;
        }
    }
    return 0;
}
