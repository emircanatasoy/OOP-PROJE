// Gorev sorumlusu: Fatih Simsek
// Tarih: 27.12.2026
// Gorev: Ders kaydi, ders birakma ve kredi kontrolu
// Ilk taslak: ChatGPT
#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include <stdexcept>
using namespace std;

#include <iostream>
#include <memory>
// Dersler kullanicilara isaret ettigi icin once dersleri siliyoruz.
Department::~Department() {
    for (Course* c : courses) delete c;
    for (User* u : users) delete u;
}

void Department::addUser(User* u) {
    unique_ptr<User> guard(u);
    if (!u) throw invalid_argument("Bos kullanici.");
    for (User* old : users)
        if (old->getID() == u->getID() || old->getUsername() == u->getUsername())
            throw logic_error("Kimlik veya kullanici adi zaten var.");
    users.push_back(u);
    guard.release();
}

void Department::addCourse(Course* c) {
    unique_ptr<Course> guard(c);
    if (!c) throw invalid_argument("Bos ders.");
    for (Course* old : courses)
        if (old->getID() == c->getID()) throw logic_error("Ders kodu zaten var.");
    courses.push_back(c);
    guard.release();
}

User* Department::login(string user, string pass) const {
    for (User* u : users)
        if (u->checkAccount(user, pass)) return u;
    throw invalid_argument("Kullanici adi veya sifre hatali.");
}

Course* Department::findCourse(int courseID) const {
    for (Course* c : courses)
        if (c->getID() == courseID) return c;
    throw invalid_argument("Ders bulunamadi.");
}

Course* Department::ownCourse(int id, const Instructor* teacher) const {
    Course* c = findCourse(id);
    if (c->getInstructor() != teacher) throw logic_error("Bu ders size ait degil.");
    return c;
}

int Department::totalCredits(int studentID) const {
    int total = 0;
    for (Course* c : courses)
        if (c->findEnrollment(studentID)) total += c->getCredits();
    return total;
}

void Department::enroll(Student* s, int courseID) {
    Course* c = findCourse(courseID);
    if (!s || c->getCredits() > s->getMaxCredits() - totalCredits(s->getID()))
        throw logic_error("Kredi siniri asildi.");
    c->enroll(s);
}

void Department::listCourses(const Instructor* teacher) const {
    cout << name << endl;
    for (Course* c : courses)
        if (!teacher || teacher == c->getInstructor()) c->printProperties();
}

void Department::listGrades(int id) const {
    for (Course* c : courses) c->printStudent(id);
    if (!totalCredits(id)) cout << "Henuz bir derse kayitli degilsiniz." << endl;
}
