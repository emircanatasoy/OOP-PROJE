// Gorev sorumlusu: Emircan Atasoy
// Tarih: 27.12.2026
// Gorev: Kullanici ve menu islemleri
// Ilk taslak: ChatGPT
#include "Menu.h"
#include <stdexcept>
using namespace std;

#include <iostream>
Menu::Menu(string t, vector<string> items) : title(t), options(items) {}

string Menu::readLine(string prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) throw runtime_error("Giris sona erdi.");
    if (line.find_first_not_of(" \t") == string::npos) throw invalid_argument("Bos giris.");
    return line;
}

int Menu::choose() const {
    cout << endl << title << endl;
    for (size_t i = 0; i < options.size(); i++) cout << i+1 << ". " << options[i] << endl;
    int choice = read<int>("Seciminiz: ");
    if (choice < 1 || choice > int(options.size())) throw invalid_argument("Gecersiz secim.");
    return choice;
}
