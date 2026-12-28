// Görev sorumlusu: Lütfullah Özbek
// Tarih: 27.12.2026
// Görev: Sınav, ödev, proje ve not doğrulama
// İlk taslak: ChatGPT
#ifndef EXAM_H
#define EXAM_H
#include <string>
#include "Assessment.h"

class Exam : public Assessment {
    double minScore;
public:
    Exam(std::string n, double w, double v = 0);
    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};
#endif
