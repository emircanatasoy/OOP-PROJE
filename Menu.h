// Gorev sorumlusu: Emircan Atasoy
// Tarih: 27.12.2026
// Gorev: Kullanici ve menu islemleri
// Ilk taslak: ChatGPT
#ifndef MENU_H
#define MENU_H
#include <string>
#include <sstream>
#include <vector>
#include <stdexcept>
class Menu {
    std::string title;
    std::vector<std::string> options;
public:
    Menu(std::string t, std::vector<std::string> items);
    int choose() const;
    static std::string readLine(std::string prompt);

    // Ayni giris kontrolunu int ve double icin kullaniyoruz.
    template<class T>
    static T read(std::string prompt) {
        std::istringstream input(readLine(prompt));
        T value;
        char extra;
        if (!(input >> value) || (input >> extra))
            throw std::invalid_argument("Gecerli bir sayi girin.");
        return value;
    }
};
#endif
