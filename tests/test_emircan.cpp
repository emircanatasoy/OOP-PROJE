// Yazan : Emircan Atasoy
// Tarih: 28.12.2026
// Konu: User, Menu ve Instructor testleri

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
// Git Bash: g++ -std=c++11 -Isrc src/[A-Z]*.cpp tests/test_emircan.cpp -o testler
// main.cpp uygulamaya aittir, testlere eklemeyin.
#include "User.h"
#include "Menu.h"
#include "Instructor.h"
#include "Department.h"
#include "Course.h"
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

void instructorTestleri() {
    // Department eklenen kullanicilari ve dersleri kendisi siler.
    Department dept("Bilgisayar Muhendisligi");
    Instructor* hoca = new Instructor(1, "Elif Aras", "earas", "12345", "Dr.");
    Instructor* diger = new Instructor(2, "Can Eren", "ceren", "67890", "Doc. Dr.");
    dept.addUser(hoca);
    dept.addUser(diger);
    Course* ders = new Course(101, "OOP", 4, 2, hoca);
    dept.addCourse(ders);

    User* hesap = hoca;
    kontrol(hesap->getID() == 1 && hesap->getName() == "Elif Aras" &&
            hesap->getUsername() == "earas", "Ogretim elemani bilgileri dogru");
    kontrol(hesap->getRole() == "Instructor", "User uzerinden dogru rol alindi");
    kontrol(dept.login("earas", "12345") == hesap, "Dogru hesaba giris yapildi");
    kontrol(!hesap->checkAccount("earas", "yanlis"), "Yanlis sifre reddedildi");

    ostringstream ekran;
    streambuf* eskiCikis = cout.rdbuf(ekran.rdbuf());
    hesap->printProperties();
    cout.rdbuf(eskiCikis);
    string yazi = ekran.str();
    kontrol(yazi.find("Elif Aras") != string::npos &&
            yazi.find("Dr.") != string::npos, "Ad ve unvan gosterildi");

    kontrol(dept.ownCourse(101, hoca) == ders, "Kendi dersine erisebildi");
    bool reddedildi = false;
    try {
        dept.ownCourse(101, diger);
    } catch (const logic_error&) {
        reddedildi = true;
    }
    kontrol(reddedildi, "Baska hocanin dersine erisim engellendi");

    // Hatali secimden sonra 8 ile cikilmali, sonraki satir okunmamali.
    istringstream giris("0\n8\nsonraki\n");
    streambuf* eskiGiris = cin.rdbuf(giris.rdbuf());
    ostringstream menu;
    eskiCikis = cout.rdbuf(menu.rdbuf());
    hesap->showMenu(dept);
    string kalan;
    getline(cin, kalan);
    cin.rdbuf(eskiGiris);
    cout.rdbuf(eskiCikis);
    kontrol(menu.str().find("Gecersiz secim") != string::npos,
            "Hatali menu secimi bildirildi");
    kontrol(kalan == "sonraki", "8 ile oturum kapandi");
}

int main() {
    cout << "KULLANICI TESTLERI" << endl;
    kullaniciTestleri();
    cout << "\nMENU TESTLERI" << endl;
    menuTestleri();
    cout << "\nINSTRUCTOR TESTLERI" << endl;
    try {
        instructorTestleri();
    } catch (const exception& e) {
        kontrol(false, string("Instructor testi durdu: ") + e.what());
    }
    cout << "\nSonuc: " << basarili << "/" << toplam << " test gecti." << endl;
    return basarili == toplam ? 0 : 1;
}
