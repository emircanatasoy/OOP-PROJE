// Görev sorumlusu: Ege Payoglu
// Tarih: 27.12.2026
#ifndef LETTERGRADING_H
#define LETTERGRADING_H
#include <string>
#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
    std::string getName() const override { return "Harf"; }
};
#endif
