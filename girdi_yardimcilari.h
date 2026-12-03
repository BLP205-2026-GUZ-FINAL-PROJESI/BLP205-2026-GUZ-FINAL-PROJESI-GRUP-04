// ORTAK ALAN - Girdi kontrolu ve konsol gorunumu
#ifndef GIRDI_YARDIMCILARI_H
#define GIRDI_YARDIMCILARI_H
#include <iostream>
#include <string>
#include <sstream>
#include <initializer_list>
#include <vector>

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

// Ortak konsol gorunumu - veri yapilarindan bagimsiz.
inline void menuBasligiYaz(const std::string& metin) {
    std::cout << "\n" << std::string(78, '=') << "\n  " << metin
              << "\n" << std::string(78, '=') << '\n';
}

inline void bolumBasligiYaz(const std::string& metin) {
    std::cout << "\n  " << metin << "\n" << std::string(78, '-') << '\n';
}

inline void menuSecenegiYaz(int no, const std::string& metin) {
    std::cout << "  [" << (no < 10 ? "0" : "") << no << "]  " << metin << '\n';
}

// Tablo hucreleri uzun metinleri kesmeden alt satira tasir.
// UTF-8 karakterlerini ortadan bolmemek icin bayt sayisi ayrica izlenir.
inline std::string tabloParcasi(std::string& metin, int genislik) {
    std::string parca;
    std::size_t i = 0;
    int sutun = 0;
    while (i < metin.size() && sutun < genislik) {
        unsigned char c = static_cast<unsigned char>(metin[i]);
        std::size_t bayt = 1;
        if (c >= 0xC2 && c <= 0xDF) bayt = 2;
        else if (c >= 0xE0 && c <= 0xEF) bayt = 3;
        else if (c >= 0xF0 && c <= 0xF4) bayt = 4;
        if (i + bayt > metin.size()) bayt = 1;
        for (std::size_t j = 1; j < bayt; j++) {
            if ((static_cast<unsigned char>(metin[i + j]) & 0xC0) != 0x80) {
                bayt = 1;
                break;
            }
        }
        if (c < 32 || c == 127) parca += ' ';
        else parca += metin.substr(i, bayt);
        i += bayt;
        sutun++;
    }
    metin.erase(0, i);
    return parca + std::string(genislik - sutun, ' ');
}

inline void tabloCizgisi(std::initializer_list<int> genislikler) {
    std::cout << '+';
    for (int genislik : genislikler) std::cout << std::string(genislik + 2, '-') << '+';
    std::cout << '\n';
}

inline void tabloSatiri(std::initializer_list<int> genislikler,
                        std::initializer_list<std::string> alanlar) {
    std::vector<std::string> kalan(alanlar);
    bool devam;
    do {
        devam = false;
        std::size_t i = 0;
        std::cout << '|';
        for (int genislik : genislikler) {
            std::cout << ' ' << tabloParcasi(kalan[i], genislik) << " |";
            if (!kalan[i].empty()) devam = true;
            i++;
        }
        std::cout << '\n';
    } while (devam);
}
#endif
