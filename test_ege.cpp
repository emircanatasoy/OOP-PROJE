// Gorev sorumlusu: Ege Payoglu
// Tarih: 28.12.2026
// Not hesaplama ve notlandirma politikalari
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>
#include <vector>
#include "Student.h"
#include "Enrollment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
using namespace std;

void test_ege() {
    Student ali(1001, "Ali Kaya", "akaya", "12345", 10);
    Student ayse(1002, "Ayse Demir", "ademir", "12345", 12);
    Exam vize("Vize", 30);
    Homework odev("Odev", 20, 10);
    Exam finalSinavi("Final", 50, 40);
    vector<Assessment*> ders = {&vize, &odev, &finalSinavi};
    LetterGrading harf;
    PassFailGrading yeterlik;
    GradingPolicy* politika = &harf;

    Enrollment a(&ali), b(&ayse);
    for (size_t i = 0; i < ders.size(); i++) {
        a.addSlot();
        b.addSlot();
    }

    // Girilmeyen notlar sifir sayilir.
    a.setScore(0, 70);
    a.calculateAverage(ders);
    assert(a.getAverage() == 21 && !a.passedAll(ders));
    cout << "1. Eksik not kontrolu gecti." << endl;

    // Ali: 21 + 16 + 30 = 67, final baraji gecildi.
    a.setScore(1, 8);
    a.setScore(2, 60);
    a.calculateAverage(ders);
    assert(a.getAverage() == 67 && a.passedAll(ders));
    a.setLetterGrade(politika->letterFor(a.getAverage(), a.passedAll(ders)));
    assert(a.getLetterGrade() == "DC");
    cout << "2. ";
    a.print(true);

    // Ayse: Ortalama 63 olsa da final 40'in altinda.
    b.setScore(0, 85);
    b.setScore(1, 10);
    b.setScore(2, 35);
    b.calculateAverage(ders);
    assert(b.getAverage() == 63 && !b.passedAll(ders));
    b.setLetterGrade(politika->letterFor(b.getAverage(), b.passedAll(ders)));
    assert(b.getLetterGrade() == "FF");
    cout << "3. ";
    b.print(true);

    // Ayni kayitlari diger politika ile degerlendir.
    politika = &yeterlik;
    assert(politika->letterFor(a.getAverage(), a.passedAll(ders)) == "YT");
    assert(politika->letterFor(b.getAverage(), b.passedAll(ders)) == "YZ");
    assert(politika->letterFor(60, true) == "YT");
    assert(politika->letterFor(59.99, true) == "YZ");
    b.setScore(2, 40);
    assert(b.passedAll(ders));
    cout << "4. YT/YZ ve final baraji kontrolleri gecti." << endl;

    // Her harf araliginin alt sinirini ve hemen altini dene.
    double sinir[] = {90, 85, 80, 75, 70, 65, 60, 50};
    string notlar[] = {"AA","BA","BB","CB","CC","DC","DD","FD","FF"};
    for (int i = 0; i < 8; i++) {
        assert(harf.letterFor(sinir[i], true) == notlar[i]);
        assert(harf.letterFor(sinir[i] - 0.01, true) == notlar[i+1]);
    }
    cout << "5. Harf notu sinirlari dogru." << endl;

    // Tek projeli ornekte once yuvarlamayi, sonra ust siniri dene.
    Project proje("Proje", 100, 10);
    vector<Assessment*> projeler = {&proje};
    Enrollment kayit(&ali);
    kayit.addSlot();
    kayit.setScore(0, 89.995);
    kayit.calculateAverage(projeler);
    assert(kayit.getAverage() == 90);
    assert(harf.letterFor(kayit.getAverage(), true) == "AA");
    kayit.setScore(0, 110);
    kayit.calculateAverage(projeler);
    assert(kayit.getAverage() == 100);
    cout << "6. Yuvarlama ve bonus kontrolleri gecti." << endl;
    cout << "test_ege basarili." << endl;
}

int main() {
    test_ege();
    return 0;
}
