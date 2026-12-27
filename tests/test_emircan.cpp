// Yazan : Emircan Atasoy
// Tarih: 27.12.2026
// Konu: User sinifinin hesap kontrolu ve Menu sinifinin giris testleri

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "User.h"
#include "Menu.h"
using namespace std;

// User soyut oldugu icin dogrudan nesnesi olusturulamaz.
// Bu sinif sadece test icindir. checkAccount fonksiyonu User'dan gelir.
class TestUser : public User {
public:
    TestUser() : User(1001, "Ali Kaya", "akaya", "12345") {}
    string getRole() const override { return "Student"; }
    void showMenu(Department&) override {}
    void printProperties() const override {}
};

int toplam = 0;
int basarili = 0;

void kontrol(bool sonuc, string aciklama) {
    toplam++;
    if (sonuc) {
        basarili++;
        cout << "[GECTI] ";
    } else {
        cout << "[KALDI] ";
    }
    cout << aciklama << endl;
}

void kullaniciTestleri() {
    TestUser kullanici;
    kontrol(kullanici.getID() == 1001, "Kullanici numarasi dogru");
    kontrol(kullanici.getName() == "Ali Kaya", "Ad ve soyad dogru");
    kontrol(kullanici.checkAccount("akaya", "12345"), "Dogru bilgilerle giris");
    kontrol(!kullanici.checkAccount("yanlis", "12345"), "Yanlis kullanici adi reddedildi");
    kontrol(!kullanici.checkAccount("akaya", "00000"), "Yanlis sifre reddedildi");
    kontrol(!kullanici.checkAccount("akaya", ""), "Bos sifre reddedildi");
}

void menuTestleri() {
    Menu menu("Ana Menu", {"Giris yap", "Dersleri listele", "Cikis"});

    // Her satir klavyeden yapilacak bir girisi temsil eder.
    // Gecersiz girislerden sonra son secimin hala calistigini da deniyoruz.
    istringstream girdiler("1\n2\n0\n4\n-1\n2abc\n1.5\n   \n3\n");
    streambuf* eskiGiris = cin.rdbuf(girdiler.rdbuf());
    int beklenen[] = {1, 2, -1, -1, -1, -1, -1, -1, 3};
    string aciklama[] = {
        "Ilk secenek kabul edildi",
        "Ikinci secenek kabul edildi",
        "Sifir reddedildi",
        "Secenek sayisini asan 4 reddedildi",
        "Negatif sayi reddedildi",
        "2abc reddedildi",
        "Ondalik menu secimi reddedildi",
        "Sadece bosluk iceren giris reddedildi",
        "Hatali girislerden sonra cikis secenegi calisti"
    };

    for (int i = 0; i < 9; i++) {
        // Menunun her testte ekrana tekrar yazilmasini engelle.
        ostringstream menuYazisi;
        streambuf* eskiCikis = cout.rdbuf(menuYazisi.rdbuf());
        bool sonuc = false;
        try {
            int secim = menu.choose();
            sonuc = (beklenen[i] != -1 && secim == beklenen[i]);
        } catch (const invalid_argument&) {
            // -1, bu giriste invalid_argument hatasi bekledigimizi gosterir.
            sonuc = (beklenen[i] == -1);
        } catch (const exception&) {
            sonuc = false;
        }
        cout.rdbuf(eskiCikis);
        kontrol(sonuc, aciklama[i]);
    }
    cin.rdbuf(eskiGiris);
}

int main() {
    cout << "KULLANICI TESTLERI" << endl;
    kullaniciTestleri();
    cout << "\nMENU TESTLERI" << endl;
    menuTestleri();
    cout << "\nSonuc: " << basarili << "/" << toplam << " test gecti." << endl;
    return basarili == toplam ? 0 : 1;
}
