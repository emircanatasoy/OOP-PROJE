// Görev sorumlusu: Ege Payoglu
// Tarih: 27.12.2026
#include "Enrollment.h"
#include "Student.h"
#include "Assessment.h"
#include <stdexcept>
using namespace std;

#include <cmath>
#include <iostream>
#include <iomanip>
Enrollment::Enrollment(Student* s) : student(s) {
    if (!s) throw invalid_argument("Öğrenci eksik.");
}

int Enrollment::getID() const { return student->getID(); }

// Yeni bir değerlendirme eklendiğinde girilmemiş not sıfırdır.
void Enrollment::addSlot() { scores.push_back(0); }

void Enrollment::setScore(int index, double score) {
    scores.at(index) = score;
}

double Enrollment::calculateAverage(const vector<Assessment*>& assessments) {
    double total = 0;
    for (size_t i = 0; i < assessments.size(); i++)
        total += assessments[i]->contribution(scores.at(i));
    // Önce toplamı yuvarla, sonra politika bu değeri kullansın.
    average = total >= 100 ? 100 : round(total * 100 + 1e-10) / 100;
    return average;
}

bool Enrollment::passedAll(const vector<Assessment*>& assessments) const {
    for (size_t i = 0; i < assessments.size(); i++)
        if (!assessments[i]->isPassing(scores.at(i))) return false;
    return true;
}

void Enrollment::print(bool finalized) const {
    cout << fixed << setprecision(2) << getID() << " | " << student->getName();
    for (double score : scores) cout << " | " << score;
    if (finalized) cout << " | " << average << " | " << letterGrade;
    else cout << " | - | -";
    cout << endl;
}
