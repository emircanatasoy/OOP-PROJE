// Görev sorumlusu: Lütfullah Özbek
// Tarih: 27.12.2026
// Görev: Sınav, ödev, proje ve not doğrulama
// İlk taslak: ChatGPT
#include "Homework.h"
#include <stdexcept>
using namespace std;

#include <cmath>
Homework::Homework(string n, double w, double v) : Assessment(n, w), maxScore(v) {
    if (!isfinite(v) || !(v > 0)) throw invalid_argument("Geçersiz maxScore değeri.");
}

double Homework::getMaxScore() const {
    return maxScore;
}

// Ödev puanını önce kendi üst sınırına bölüyoruz.
double Homework::contribution(double score) const {
    validateScore(score);
    return getWeight() * (score / maxScore);
}
