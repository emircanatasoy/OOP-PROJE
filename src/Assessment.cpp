// Görev sorumlusu: Lütfullah Özbek
// Tarih: 27.12.2026
// Görev: Sınav, ödev, proje ve not doğrulama
// İlk taslak: ChatGPT
#include "Assessment.h"
#include <stdexcept>
using namespace std;

Assessment::Assessment(string n, double w) : name(n), weight(w) {
    if (!(w > 0 && w <= 100)) throw invalid_argument("Ağırlık 0'dan büyük ve en fazla 100 olmalı.");
}

// Üst sınır, değerlendirmenin türüne göre değişir.
void Assessment::validateScore(double score) const {
    if (!(score >= 0 && score <= getMaxScore()))
        throw invalid_argument("Not izin verilen aralığın dışında.");
}

bool Assessment::isPassing(double) const {
    return true;
}
