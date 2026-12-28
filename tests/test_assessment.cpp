// Görev sorumlusu: Lütfullah Özbek
// Tarih: 27.12.2026
// Görev: Değerlendirme class'larının testi
// İlk taslak: Claude
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
using namespace std;

int main() {
    Exam midterm("Midterm", 30);
    Homework homework("Homework", 20, 10);
    Exam finalExam("Final", 50, 40);
    Project project("Project", 40, 10);

    cout << fixed << setprecision(2);

    // Beklenen: 67.00
    double average = midterm.contribution(70) + homework.contribution(8)
                   + finalExam.contribution(60);
    cout << "Ortalama: " << average << endl;

    // Final barajı 40: 35 kalır, 40 geçer
    cout << "35: " << (finalExam.isPassing(35) ? "gecti" : "kaldi") << endl;
    cout << "40: " << (finalExam.isPassing(40) ? "gecti" : "kaldi") << endl;

    // Bonuslu proje, beklenen: 44.00
    cout << "Proje katkisi: " << project.contribution(110) << endl;

    // Geçersiz not reddedilmeli
    try {
        midterm.validateScore(101);
        cout << "HATA: 101 kabul edildi" << endl;
    } catch (const invalid_argument& e) {
        cout << "101 reddedildi: " << e.what() << endl;
    }
    return 0;
}
