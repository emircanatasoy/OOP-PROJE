// Görev sorumlusu: Lütfullah Özbek
// Tarih: 27.12.2026
// Görev: Sınav, ödev, proje ve not doğrulama
// İlk taslak: ChatGPT
#ifndef ASSESSMENT_H
#define ASSESSMENT_H
#include <string>

class Assessment {
    std::string name;
    double weight;
public:
    Assessment(std::string n, double w);
    virtual ~Assessment() = default;
    std::string getName() const { return name; }
    double getWeight() const { return weight; }
    virtual double getMaxScore() const = 0;
    void validateScore(double score) const;
    virtual double contribution(double score) const = 0;
    virtual bool isPassing(double score) const;
};
#endif
