// Gorev sorumlusu: Fatih Simsek
// Tarih: 29.12.2026
// Student, Department ve Course testleri
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "Exam.h"
#include "Homework.h"
#include "PassFailGrading.h"
#include <cassert>
#include <iostream>
#include <stdexcept>
#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
using namespace std;

// Bir kural ihlalinde hata bekliyoruz. Islem kabul edilirse test durur.
template<class T>
static void hataBekle(T islem) {
    try {
        islem();
    } catch (const logic_error& hata) {
        cout << "   Beklenen hata: " << hata.what() << endl;
        return;
    }
    throw runtime_error("Test basarisiz: Gecersiz islem kabul edildi.");
}

void test_fatih() {
    Department dept("Bilgisayar Muhendisligi");
    Instructor* hoca = new Instructor(1, "Elif", "elif", "12345", "Dr.");
    Student* ali = new Student(1001, "Ali", "ali", "12345", 4);
    Student* ayse = new Student(1002, "Ayse", "ayse", "12345", 10);
    dept.addUser(hoca);
    dept.addUser(ali);
    dept.addUser(ayse);

    Course* oop = new Course(101, "OOP", 4, 1, hoca);
    Course* lab = new Course(102, "Lab", 2, 3, hoca);
    dept.addCourse(oop);
    dept.addCourse(lab);

    // Ali tam kredi sinirinda kayit olabilir.
    dept.enroll(ali, 101);
    assert(oop->findEnrollment(1001) != nullptr);
    assert(dept.totalCredits(1001) == 4 && ali->getCredits() == 4);
    cout << "1. Ders kaydi basarili." << endl;

    // Ayse'nin kredisi yeterli fakat kontenjan dolu.
    try {
        dept.enroll(ayse, 101);
        assert(false);
    } catch (const logic_error& e) {
        cout << "2. " << e.what() << endl;
    }
    assert(!oop->findEnrollment(1002) && ayse->getCredits() == 0);

    // Ali 2 kredi daha alamaz.
    try {
        dept.enroll(ali, 102);
        assert(false);
    } catch (const logic_error& e) {
        cout << "3. " << e.what() << endl;
    }
    assert(!lab->findEnrollment(1001) && dept.totalCredits(1001) == 4);

    // Bos yer olsa bile ayni derse ikinci kez kayit yapilamaz.
    dept.enroll(ayse, 102);
    try {
        dept.enroll(ayse, 102);
        assert(false);
    } catch (const logic_error& e) {
        cout << "4. " << e.what() << endl;
    }
    assert(ayse->getCredits() == 2 && dept.totalCredits(1002) == 2);

    // Ali dersi birakinca kredisi sifirlanir ve Ayse kaydolabilir.
    oop->drop(1001);
    assert(!oop->findEnrollment(1001));
    assert(ali->getCredits() == 0 && dept.totalCredits(1001) == 0);
    dept.enroll(ayse, 101);
    assert(oop->findEnrollment(1002) != nullptr);
    assert(dept.totalCredits(1002) == 6 && ayse->getCredits() == 6);
    cout << "5. Ders birakildi ve bosalan yere kayit yapildi." << endl;
 
    // Ayse zaten iki derse de kayitli. Degerlendirmeler sonradan ekleniyor.
    assert(oop->getStatus() == CourseStatus::Open);
    assert(oop->getInstructor() == hoca && oop->getCredits() == 4);
    oop->addAssessment(new Exam("Vize", 30));
    oop->addAssessment(new Homework("Odev", 20, 10));
    hataBekle([&]{ oop->startGrading(); });
    hataBekle([&]{ oop->addAssessment(new Exam("Final", 51)); });
    assert(oop->totalWeight() == 50 && oop->getStatus() == CourseStatus::Open);
    oop->addAssessment(new Exam("Final", 50, 40));
    assert(oop->totalWeight() == 100);
    cout << "6. Agirlik kontrolu gecti." << endl;

    // Open durumunda not girilemez ve notlar kesinlestirilemez.
    hataBekle([&]{ oop->enterScore(1002, 0, 70); });
    hataBekle([&]{ oop->finalizeGrades(); });
    oop->startGrading();
    assert(oop->getStatus() == CourseStatus::Grading);
    hataBekle([&]{ oop->drop(1002); });
    hataBekle([&]{ oop->setPolicy(new PassFailGrading()); });
    assert(oop->findEnrollment(1002) && ayse->getCredits() == 6);
    cout << "7. Not girisi basladi, kayit ve politika korundu." << endl;

    // Odevin ust siniri 10. Hatali giris onceki 8 puani bozmamali.
    oop->enterScore(1002, 0, 70);
    oop->enterScore(1002, 1, 8);
    oop->enterScore(1002, 2, 60);
    hataBekle([&]{ oop->enterScore(1002, 1, 11); });
    hataBekle([&]{ oop->enterScore(1002, 3, 50); });
    hataBekle([&]{ oop->enterScore(1001, 0, 50); });
    oop->finalizeGrades();
    assert(oop->getStatus() == CourseStatus::Finalized);
    const Enrollment* kayit = oop->findEnrollment(1002);
    assert(kayit && kayit->getAverage() == 67 && kayit->getLetterGrade() == "DC");
    cout << "8. Ortalama 67, harf notu DC." << endl;
    oop->printGradeList();

    // Kesinlesen ders geri acilamaz ve notu degistirilemez.
    hataBekle([&]{ oop->startGrading(); });
    hataBekle([&]{ oop->enterScore(1002, 2, 95); });
    hataBekle([&]{ oop->finalizeGrades(); });
    assert(oop->getStatus() == CourseStatus::Finalized);
    assert(kayit->getAverage() == 67 && kayit->getLetterGrade() == "DC");
    cout << "9. Kesinlesen sonuc korundu." << endl;

    // Lab dersinde bos yer var. Not girisi basladigi icin Ali kaydolamaz.
    lab->setPolicy(new PassFailGrading());
    lab->addAssessment(new Homework("Odev 1", 25, 10));
    lab->addAssessment(new Homework("Odev 2", 25, 10));
    lab->addAssessment(new Exam("Final", 50));
    lab->startGrading();
    hataBekle([&]{ dept.enroll(ali, 102); });
    hataBekle([&]{ lab->addAssessment(new Exam("Ek", 1)); });
    assert(!lab->findEnrollment(1001) && ali->getCredits() == 0);
    lab->enterScore(1002, 0, 6);
    lab->enterScore(1002, 1, 6);
    lab->enterScore(1002, 2, 60);
    lab->finalizeGrades();
    const Enrollment* sonuc = lab->findEnrollment(1002);
    assert(sonuc && sonuc->getAverage() == 60 && sonuc->getLetterGrade() == "YT");
    cout << "10. Lab dersinde kayit kapali, ortalama 60 ve sonuc YT." << endl;
    cout << "test_fatih basarili." << endl;
}

int main() {
    test_fatih();
    return 0;
}
