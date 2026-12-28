// Görev sorumlusu: Ege Payoglu
// Tarih: 27.12.2026
#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H
#include <string>
#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
    std::string getName() const override { return "YT/YZ"; }
};
#endif
