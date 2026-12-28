// Görev sorumlusu: Ege Payoglu
// Tarih: 27.12.2026
#include "PassFailGrading.h"
#include <stdexcept>
using namespace std;

// passed, bütün sınav barajlarının sağlandığını gösterir.
string PassFailGrading::letterFor(double average, bool passed) const {
    return passed && average >= 60 ? "YT" : "YZ";
}
