// Görev sorumlusu: Lütfullah Özbek
// Tarih: 27.12.2026
// Görev: Sınav, ödev, proje ve not doğrulama
// İlk taslak: ChatGPT
#ifndef HOMEWORK_H
#define HOMEWORK_H
#include <string>
#include "Assessment.h"

class Homework : public Assessment {
    double maxScore;
public:
    Homework(std::string n, double w, double v);
    double getMaxScore() const override;
    double contribution(double score) const override;
};
#endif
