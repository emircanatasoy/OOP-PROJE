// Görev sorumlusu: Lütfullah Özbek
// Tarih: 27.12.2026
// Görev: Sınav, ödev, proje ve not doğrulama
// İlk taslak: ChatGPT
#ifndef PROJECT_H
#define PROJECT_H
#include <string>
#include "Assessment.h"

class Project : public Assessment {
    double bonusLimit;
public:
    Project(std::string n, double w, double v = 0);
    double getMaxScore() const override;
    double contribution(double score) const override;
};
#endif
