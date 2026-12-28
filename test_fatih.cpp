// Gorev sorumlusu: Fatih Simsek
// Tarih: 28.12.2026
// Ders kaydi, kredi siniri, kontenjan ve ders birakma
#include <cassert>
#include <iostream>
#include <stdexcept>
#include "Department.h"
#include "Course.h"
#include "Student.h"
#include "Instructor.h"
using namespace std;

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
    cout << "test_fatih basarili." << endl;
}

int main() {
    test_fatih();
    return 0;
}
