// Görev sorumlusu: Lütfullah Özbek
// Tarih: 27.12.2026
// Görev: Sınav, ödev, proje ve not doğrulama
// İlk taslak: ChatGPT
#include "Project.h"
#include <stdexcept>
using namespace std;

#include <cmath>
Project::Project(string n, double w, double v) : Assessment(n, w), bonusLimit(v) {
    if (!isfinite(v) || !(v >= 0)) throw invalid_argument("Geçersiz bonusLimit değeri.");
}

double Project::getMaxScore() const {
    return 100 + bonusLimit;
}

// Bonus, üst sınırı artırır ama bölen yine 100 olur.
double Project::contribution(double score) const {
    validateScore(score);
    return getWeight() * (score / 100);
}
