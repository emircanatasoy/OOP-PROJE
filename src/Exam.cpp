// Görev sorumlusu: Lütfullah Özbek
// Tarih: 27.12.2026
// Görev: Sınav, ödev, proje ve not doğrulama
// İlk taslak: ChatGPT
#include "Exam.h"
#include <stdexcept>
using namespace std;

#include <cmath>
Exam::Exam(string n, double w, double v) : Assessment(n, w), minScore(v) {
    if (!isfinite(v) || !(v >= 0 && v <= 100)) throw invalid_argument("Geçersiz minScore değeri.");
}

double Exam::getMaxScore() const {
    return 100;
}

// Sınav puanı 100 üzerinden alınır.
double Exam::contribution(double score) const {
    validateScore(score);
    return getWeight() * (score / 100);
}

bool Exam::isPassing(double score) const {
    return score >= minScore;
}
