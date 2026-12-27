// Gorev sorumlusu: Emircan Atasoy
// Tarih: 27.12.2026
// Gorev: Kullanici ve menu islemleri
// Ilk taslak: ChatGPT
#include "User.h"
#include <stdexcept>
using namespace std;

User::User(int id, string n, string u, string p)
    : userID(id), name(n), username(u), password(p) {}

// Parola icin disariya bir getter vermiyoruz.
bool User::checkAccount(string user, string pass) const {
    return user == username && pass == password;
}
