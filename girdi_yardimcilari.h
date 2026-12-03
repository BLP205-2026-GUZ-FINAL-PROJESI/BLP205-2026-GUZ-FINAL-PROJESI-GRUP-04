#ifndef GIRDI_YARDIMCILARI_H
#define GIRDI_YARDIMCILARI_H
#include <iostream>
#include <string>
#include <sstream>

// Hatali giriste tekrar sorar. EOF durumunda ana programa haber verir.
inline bool tamSayiOku(const std::string& mesaj, int& sayi, int altSinir, int ustSinir) {
    std::string satir;
    while (true) {
        std::cout << mesaj;
        if (!std::getline(std::cin, satir)) {
            return false;
        }
        std::istringstream girdiAkisi(satir);
        char fazladanKarakter;
        if (girdiAkisi >> sayi && !(girdiAkisi >> fazladanKarakter) && sayi >= altSinir && sayi <= ustSinir) {
            return true;
        }
        std::cout << "[HATA] Gecersiz deger. Tekrar deneyin.\n";
    }
}

const int METIN_UST_SINIRI = 120;

inline bool gecerliMetin(const std::string& metin) {
    return metin.find_first_not_of(" \t\r\n") != std::string::npos &&
           metin.find_first_of("|\r\n") == std::string::npos &&
           metin.size() <= METIN_UST_SINIRI;
}

inline bool gecerliMetinOku(const std::string& mesaj, std::string& metin) {
    while (true) {
        std::cout << mesaj;
        if (!std::getline(std::cin, metin)) {
            return false;
        }
        if (gecerliMetin(metin)) {
            return true;
        }
        std::cout << "[HATA] Bos, 120 karakterden uzun veya | iceren metin kullanilamaz.\n";
    }
}

inline void menuBasligiYaz(const std::string& metin) {
    std::cout << "\n============================================================\n"
              << metin << "\n============================================================\n";
}
#endif
