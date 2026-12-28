// Gorev sorumlusu: Henuz belirlenmedi
// Tarih: 27.12.2026
// Gorev: Ders durumu, kayit ve not islemlerinin koordinasyonu
#include "Course.h"
#include "Instructor.h"
#include "Student.h"
#include "Assessment.h"
#include "LetterGrading.h"
#include <stdexcept>
using namespace std;

#include <iostream>
#include <iomanip>
#include <cmath>
#include <memory>
Course::Course(int id, string n, int cr, int cap, Instructor* teacher)
    : courseID(id), name(n), credits(cr), capacity(cap), instructor(teacher) {
    if (!teacher || cr <= 0 || cap <= 0) throw invalid_argument("Ders bilgileri gecersiz.");
    policy = new LetterGrading();
}

Course::~Course() {
    for (Assessment* a : assessments) delete a;
    delete policy;
}

void Course::requireStatus(CourseStatus expected) const {
    if (status != expected) throw logic_error("Dersin mevcut durumunda bu islem yapilamaz.");
}

double Course::totalWeight() const {
    double total = 0;
    for (Assessment* a : assessments) total += a->getWeight();
    return total;
}

// Yeni nesneyi hata durumunda da serbest birak.
void Course::addAssessment(Assessment* a) {
    unique_ptr<Assessment> guard(a);
    requireStatus(CourseStatus::Open);
    if (!a || totalWeight() + a->getWeight() > 100 + 1e-9)
        throw invalid_argument("Toplam agirlik %100'u asamaz.");
    assessments.push_back(a);
    guard.release();
    for (Enrollment& e : enrollments) e.addSlot();
}

void Course::setPolicy(GradingPolicy* p) {
    unique_ptr<GradingPolicy> guard(p);
    requireStatus(CourseStatus::Open);
    if (!p) throw invalid_argument("Politika bos olamaz.");
    delete policy;
    policy = guard.release();
}

const Enrollment* Course::findEnrollment(int id) const {
    for (const Enrollment& e : enrollments)
        if (e.getID() == id) return &e;
    return nullptr;
}

void Course::enroll(Student* s) {
    requireStatus(CourseStatus::Open);
    if (!s) throw invalid_argument("Ogrenci bulunamadi.");
    if (findEnrollment(s->getID())) throw logic_error("Bu derse zaten kayitlisiniz.");
    if (int(enrollments.size()) >= capacity) throw logic_error("Kontenjan dolu.");
    if (credits > s->getMaxCredits() - s->getCredits()) throw logic_error("Kredi siniri asildi.");
    Enrollment e(s);
    for (size_t i = 0; i < assessments.size(); i++) e.addSlot();
    enrollments.push_back(e);
    s->currentCredits += credits;
}

void Course::drop(int studentID) {
    requireStatus(CourseStatus::Open);
    for (auto it = enrollments.begin(); it != enrollments.end(); ++it) {
        if (it->getID() == studentID) {
            it->getStudent()->currentCredits -= credits;
            enrollments.erase(it);
            return;
        }
    }
    throw logic_error("Bu derse kayitli degilsiniz.");
}

void Course::startGrading() {
    requireStatus(CourseStatus::Open);
    // Ondalik agirliklardaki kucuk hesaplama farklarini yok say.
    if (abs(totalWeight() - 100) > 1e-9) throw logic_error("Toplam agirlik %100 olmali.");
    status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, int index, double score) {
    requireStatus(CourseStatus::Grading);
    if (index < 0 || index >= int(assessments.size())) throw out_of_range("Gecersiz sira.");
    assessments[index]->validateScore(score);
    for (Enrollment& e : enrollments) {
        if (e.getID() == studentID) {
            e.setScore(index, score);
            return;
        }
    }
    throw logic_error("Ogrenci bu derse kayitli degil.");
}

void Course::finalizeGrades() {
    requireStatus(CourseStatus::Grading);
    for (Enrollment& e : enrollments) {
        double avg = e.calculateAverage(assessments);
        e.setLetterGrade(policy->letterFor(avg, e.passedAll(assessments)));
    }
    status = CourseStatus::Finalized;
}

void Course::printProperties() const {
    string state = "Acik";
    if (status == CourseStatus::Grading) state = "Not girisi";
    if (status == CourseStatus::Finalized) state = "Kesinlesti";
    cout << courseID << " " << name << " | " << credits << " kredi | "
         << enrollments.size() << "/" << capacity << " | " << instructor->getName()
         << " | " << state << " | " << policy->getName() << " | %" << totalWeight() << endl;
}

void Course::printAssessments() const {
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < assessments.size(); i++)
        cout << i+1 << ". " << assessments[i]->getName() << " | %"
             << assessments[i]->getWeight() << " | en cok " << assessments[i]->getMaxScore() << endl;
}

void Course::printHeader() const {
    printProperties();
    cout << "No | Ad Soyad";
    for (Assessment* a : assessments) cout << " | " << a->getName();
    cout << " | Ortalama | Harf" << endl;
}

void Course::printGradeList() const {
    printHeader();
    for (const Enrollment& e : enrollments) e.print(status == CourseStatus::Finalized);
}

void Course::printStudent(int id) const {
    const Enrollment* e = findEnrollment(id);
    if (e) {
        printHeader();
        e->print(status == CourseStatus::Finalized);
    }
}
