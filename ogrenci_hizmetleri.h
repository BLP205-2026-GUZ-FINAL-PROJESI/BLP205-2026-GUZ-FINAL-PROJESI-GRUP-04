// MODUL 2 - Islem gecmisi (Stack) ve odunc sirasi (Queue)
#ifndef OGRENCI_HIZMETLERI_H
#define OGRENCI_HIZMETLERI_H
#include <string>
#include "modul1_kitap_katalogu.h"
struct IslemDugumu {
    std::string aciklama;
    IslemDugumu* next;
};
struct OduncTalebi {
    std::string ogrenciNo;
    std::string adSoyad;
    int kitapId;
    std::string kitapAdi;
    std::string yazarAdi;
    int sayfaSayisi;
};
struct TalepDugumu {
    OduncTalebi kayit;
    TalepDugumu* next;
};
struct OgrenciHizmetleri {
    IslemDugumu* top = nullptr;
    TalepDugumu* front = nullptr;
    TalepDugumu* rear = nullptr;
};
void push(OgrenciHizmetleri& hizmetler, const std::string& aciklama);
bool pop(OgrenciHizmetleri& hizmetler, std::string& aciklama);
bool peek(const OgrenciHizmetleri& hizmetler, std::string& aciklama);
void yiginiListele(const OgrenciHizmetleri& hizmetler);
void enqueue(OgrenciHizmetleri& hizmetler, const OduncTalebi& talep);
bool dequeue(OgrenciHizmetleri& hizmetler, OduncTalebi& talep);
void kuyruguListele(const OgrenciHizmetleri& hizmetler);
int talepSayisi(const OgrenciHizmetleri& hizmetler);
void hizmetleriTemizle(OgrenciHizmetleri& hizmetler);
void ornekHizmetleriYukle(OgrenciHizmetleri& hizmetler, const KitapKatalogu& katalog);
void ogrenciHizmetleriMenusu(OgrenciHizmetleri& hizmetler, const KitapKatalogu& katalog);
#endif
