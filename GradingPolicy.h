// Görev sorumlusu: Ege Payoglu
// Tarih: 27.12.2026
#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H
#include <string>

class GradingPolicy {
public:
    virtual ~GradingPolicy();
    virtual std::string letterFor(double average, bool passed) const = 0;
    virtual std::string getName() const = 0;
};
#endif
