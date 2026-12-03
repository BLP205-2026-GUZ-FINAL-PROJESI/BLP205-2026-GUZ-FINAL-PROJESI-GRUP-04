#ifndef KITAP_KATALOGU_H
#define KITAP_KATALOGU_H
#include <string>

struct Kitap {
    int id;
    std::string kitapAdi;
    std::string yazarAdi;
    int sayfaSayisi;
};
struct KitapDugumu {
    Kitap kayit;
    KitapDugumu* next;
    KitapDugumu* prev;
};
struct DuyuruDugumu {
    std::string metin;
    DuyuruDugumu* next;
};
struct KitapKatalogu {
    KitapDugumu* head = nullptr;
    KitapDugumu* tail = nullptr;
    DuyuruDugumu* sonDuyuru = nullptr;
};
KitapDugumu* kitapIdIleBul(const KitapKatalogu& katalog, int id);
bool kitabiBasaEkle(KitapKatalogu& katalog, const Kitap& kitap);
bool kitabiSonaEkle(KitapKatalogu& katalog, const Kitap& kitap);
bool kitabiOnceyeEkle(KitapKatalogu& katalog, const Kitap& kitap, int hedefId);
bool kitabiSil(KitapKatalogu& katalog, int id);
int kitapSayisi(const KitapKatalogu& katalog);
int duyuruSayisi(const KitapKatalogu& katalog);
void kitapBilgisiYaz(const Kitap& kitap);
void kitaplariListele(const KitapKatalogu& katalog, bool tersYon);
void kataloguAnalizEt(const KitapKatalogu& katalog);
void sayfaEsiginiAsanlariListele(const KitapKatalogu& katalog, int esik);
void duyuruEkle(KitapKatalogu& katalog, const std::string& metin);
void duyurulariListele(const KitapKatalogu& katalog);
bool kataloguDosyayaYaz(const KitapKatalogu& katalog, const std::string& yol);
bool dosyaSatirlariniGoster(const std::string& yol);
void kataloguTemizle(KitapKatalogu& katalog);
void ornekKataloguYukle(KitapKatalogu& katalog);
void katalogMenusu(KitapKatalogu& katalog);
#endif
