#include "kitap_katalogu.h"
#include "girdi_yardimcilari.h"
#include <fstream>
#include <iomanip>
#include <climits>
using namespace std;

KitapDugumu* kitapIdIleBul(const KitapKatalogu& katalog, int id) {
    for (KitapDugumu* dugum = katalog.head; dugum != nullptr; dugum = dugum->next) {
        if (dugum->kayit.id == id) {
            return dugum;
        }
    }
    return nullptr;
}

// Yeni dugumun iki yonlu baglantilari kurulur.
static bool gecerliYeniKitap(const KitapKatalogu& katalog, const Kitap& kitap) {
    return kitap.id > 0 && kitap.sayfaSayisi > 0 &&
           gecerliMetin(kitap.kitapAdi) && gecerliMetin(kitap.yazarAdi) &&
           kitapIdIleBul(katalog, kitap.id) == nullptr;
}

bool kitabiBasaEkle(KitapKatalogu& katalog, const Kitap& kitap) {
    if (!gecerliYeniKitap(katalog, kitap)) {
        return false;
    }
    KitapDugumu* yeniDugum = new KitapDugumu{kitap, katalog.head, nullptr};
    if (katalog.head != nullptr) katalog.head->prev = yeniDugum;
    else katalog.tail = yeniDugum;
    katalog.head = yeniDugum;
    return true;
}

bool kitabiSonaEkle(KitapKatalogu& katalog, const Kitap& kitap) {
    if (!gecerliYeniKitap(katalog, kitap)) {
        return false;
    }
    KitapDugumu* yeniDugum = new KitapDugumu{kitap, nullptr, katalog.tail};
    if (katalog.tail != nullptr) katalog.tail->next = yeniDugum;
    else katalog.head = yeniDugum;
    katalog.tail = yeniDugum;
    return true;
}

bool kitabiOnceyeEkle(KitapKatalogu& katalog, const Kitap& kitap, int hedefId) {
    KitapDugumu* hedef = kitapIdIleBul(katalog, hedefId);
    if (hedef == nullptr || !gecerliYeniKitap(katalog, kitap)) {
        return false;
    }
    KitapDugumu* yeniDugum = new KitapDugumu{kitap, hedef, hedef->prev};
    if (hedef->prev != nullptr) hedef->prev->next = yeniDugum;
    else katalog.head = yeniDugum;
    hedef->prev = yeniDugum;
    return true;
}

bool kitabiSil(KitapKatalogu& katalog, int id) {
    KitapDugumu* dugum = kitapIdIleBul(katalog, id);
    if (dugum == nullptr) {
        return false;
    }
    if (dugum->prev != nullptr) dugum->prev->next = dugum->next;
    else katalog.head = dugum->next;
    if (dugum->next != nullptr) dugum->next->prev = dugum->prev;
    else katalog.tail = dugum->prev;
    delete dugum;
    return true;
}

int kitapSayisi(const KitapKatalogu& katalog) {
    int sayi = 0;
    for (KitapDugumu* dugum = katalog.head; dugum != nullptr; dugum = dugum->next) sayi++;
    return sayi;
}

void kitapBilgisiYaz(const Kitap& kitap) {
    cout << "ID: " << kitap.id << " | " << kitap.kitapAdi << " | " << kitap.yazarAdi
         << " | " << kitap.sayfaSayisi << " sayfa\n";
}

void kitaplariListele(const KitapKatalogu& katalog, bool tersYon) {
    if (katalog.head == nullptr) {
        cout << "Katalog bos.\n";
        return;
    }
    KitapDugumu* dugum = tersYon ? katalog.tail : katalog.head;
    while (dugum != nullptr) {
        kitapBilgisiYaz(dugum->kayit);
        dugum = tersYon ? dugum->prev : dugum->next;
    }
}

void kataloguAnalizEt(const KitapKatalogu& katalog) {
    if (katalog.head == nullptr) {
        cout << "Katalog bos.\n";
        return;
    }
    int adet = 0;
    long long toplam = 0;
    KitapDugumu* enAz = katalog.head;
    KitapDugumu* enCok = katalog.head;
    for (KitapDugumu* dugum = katalog.head; dugum != nullptr; dugum = dugum->next) {
        adet++;
        toplam += dugum->kayit.sayfaSayisi;
        if (dugum->kayit.sayfaSayisi < enAz->kayit.sayfaSayisi) enAz = dugum;
        if (dugum->kayit.sayfaSayisi > enCok->kayit.sayfaSayisi) enCok = dugum;
    }
    cout << "Toplam kitap: " << adet << "\nToplam sayfa: " << toplam
         << "\nOrtalama sayfa: " << fixed << setprecision(2) << static_cast<double>(toplam) / adet
         << defaultfloat << "\nEn az sayfali: ";
    kitapBilgisiYaz(enAz->kayit);
    cout << "En cok sayfali: ";
    kitapBilgisiYaz(enCok->kayit);
}

void sayfaEsiginiAsanlariListele(const KitapKatalogu& katalog, int esik) {
    bool bulundu = false;
    for (KitapDugumu* dugum = katalog.head; dugum != nullptr; dugum = dugum->next) {
        if (dugum->kayit.sayfaSayisi > esik) {
            kitapBilgisiYaz(dugum->kayit);
            bulundu = true;
        }
    }
    if (!bulundu) cout << "Esigi asan kitap yok.\n";
}

void duyuruEkle(KitapKatalogu& katalog, const string& metin) {
    DuyuruDugumu* yeniDugum = new DuyuruDugumu{metin, nullptr};
    if (katalog.sonDuyuru == nullptr) yeniDugum->next = yeniDugum;
    else {
        yeniDugum->next = katalog.sonDuyuru->next;
        katalog.sonDuyuru->next = yeniDugum;
    }
    katalog.sonDuyuru = yeniDugum;
}

int duyuruSayisi(const KitapKatalogu& katalog) {
    if (katalog.sonDuyuru == nullptr) {
        return 0;
    }
    int adet = 0;
    DuyuruDugumu* ilkDuyuru = katalog.sonDuyuru->next;
    DuyuruDugumu* dugum = ilkDuyuru;
    do {
        adet++;
        dugum = dugum->next;
    } while (dugum != ilkDuyuru);
    return adet;
}

void duyurulariListele(const KitapKatalogu& katalog) {
    if (katalog.sonDuyuru == nullptr) {
        cout << "Duyuru yok.\n";
        return;
    }
    DuyuruDugumu* ilkDuyuru = katalog.sonDuyuru->next;
    DuyuruDugumu* dugum = ilkDuyuru;
    int sira = 1;
    // Ilk dugume geri donuldugunde bir tam tur bitmistir.
    do {
        cout << sira++ << ". " << dugum->metin << '\n';
        dugum = dugum->next;
    } while (dugum != ilkDuyuru);
}

bool kataloguDosyayaYaz(const KitapKatalogu& katalog, const string& yol) {
    ofstream dosya(yol.c_str());
    if (!dosya) {
        return false;
    }
    for (KitapDugumu* dugum = katalog.head; dugum != nullptr; dugum = dugum->next) {
        const Kitap& kitap = dugum->kayit;
        dosya << kitap.id << '|' << kitap.kitapAdi << '|' << kitap.yazarAdi << '|' << kitap.sayfaSayisi << '\n';
    }
    dosya.close();
    return !dosya.fail();
}

bool dosyaSatirlariniGoster(const string& yol) {
    ifstream dosya(yol.c_str());
    if (!dosya) {
        return false;
    }
    string satir;
    bool bos = true;
    while (getline(dosya, satir)) {
        cout << satir << '\n';
        bos = false;
    }
    // Okuma hatasi, bos dosya ile ayni durum degildir.
    if (dosya.bad()) {
        return false;
    }
    if (bos) {
        cout << "Dosya bos.\n";
    }
    return true;
}

void kataloguTemizle(KitapKatalogu& katalog) {
    while (katalog.head != nullptr) {
        KitapDugumu* silinecekDugum = katalog.head;
        katalog.head = katalog.head->next;
        delete silinecekDugum;
    }
    katalog.tail = nullptr;
    if (katalog.sonDuyuru != nullptr) {
        DuyuruDugumu* dugum = katalog.sonDuyuru->next;
        katalog.sonDuyuru->next = nullptr; // Dairesel baglantiyi ac.
        while (dugum != nullptr) {
            DuyuruDugumu* silinecekDugum = dugum;
            dugum = dugum->next;
            delete silinecekDugum;
        }
        katalog.sonDuyuru = nullptr;
    }
}

void ornekKataloguYukle(KitapKatalogu& katalog) {
    kitabiSonaEkle(katalog, {104, "Veri Yapilari", "Ahmet Kaya", 320});
    kitabiSonaEkle(katalog, {101, "Algoritma Temelleri", "Deniz Aydin", 240});
    kitabiSonaEkle(katalog, {106, "Bilgisayar Aglari", "Ece Yilmaz", 410});
    kitabiSonaEkle(katalog, {102, "C++ Programlama", "Ali Demir", 280});
    kitabiSonaEkle(katalog, {105, "Veritabani Sistemleri", "Selin Ak", 360});
    kitabiSonaEkle(katalog, {103, "Isletim Sistemleri", "Mert Arslan", 280});
    duyuruEkle(katalog, "Final haftasinda kutuphane 22:00'ye kadar aciktir.");
    duyuruEkle(katalog, "Yeni kitaplar katalogda yerini aldi.");
}

static bool kitapBilgisiOku(Kitap& kitap) {
    return tamSayiOku("Kitap ID: ", kitap.id, 1, INT_MAX) &&
           gecerliMetinOku("Kitap adi: ", kitap.kitapAdi) && gecerliMetinOku("Yazar adi: ", kitap.yazarAdi) &&
           tamSayiOku("Sayfa sayisi: ", kitap.sayfaSayisi, 1, INT_MAX);
}
// false donusu girdi akisinin sona erdigini belirtir.
static bool kitapEklemeIslemi(KitapKatalogu& katalog, int secim) {
    Kitap kitap;
    int hedef = 0;
    if (secim == 3 && !tamSayiOku("Hedef ID: ", hedef, 1, INT_MAX)) {
        return false;
    }
    if (!kitapBilgisiOku(kitap)) {
        return false;
    }
    bool sonuc;
    if (secim == 1) sonuc = kitabiBasaEkle(katalog, kitap);
    else if (secim == 2) sonuc = kitabiSonaEkle(katalog, kitap);
    else sonuc = kitabiOnceyeEkle(katalog, kitap, hedef);
    cout << (sonuc ? "[OK] Kitap eklendi.\n" : "[HATA] Tekrarli ID, gecersiz kitap veya hedef bulunamadi.\n");
    return true;
}

void katalogMenusu(KitapKatalogu& katalog) {
    int secim;
    while (true) {
        menuBasligiYaz("MODUL 1 - KITAP KATALOGU VE DUYURULAR");
        cout << "1. Basa ekle\n2. Sona ekle\n3. ID oncesine ekle\n4. ID ile sil\n"
             << "5. Ileri listele\n6. Geri listele\n7. Katalog analizi\n8. Sayfa esigini asanlar\n"
             << "9. Duyuru ekle\n10. Duyurulari listele\n11. Dosyaya yaz\n12. Dosyadan oku\n0. Ana menu\n";
        if (!tamSayiOku("Secim: ", secim, 0, 12) || secim == 0) {
            return;
        }
        if (secim >= 1 && secim <= 3) {
            if (!kitapEklemeIslemi(katalog, secim)) {
                return;
            }
        } else if (secim == 4) {
            int id;
            if (!tamSayiOku("Silinecek ID: ", id, 1, INT_MAX)) {
                return;
            }
            cout << (kitabiSil(katalog, id) ? "[OK] Kitap silindi.\n" : "Kitap bulunamadi.\n");
        } else if (secim == 5 || secim == 6) kitaplariListele(katalog, secim == 6);
        else if (secim == 7) kataloguAnalizEt(katalog);
        else if (secim == 8) {
            int esik;
            if (!tamSayiOku("Sayfa esigi: ", esik, 0, INT_MAX)) {
                return;
            }
            sayfaEsiginiAsanlariListele(katalog, esik);
        } else if (secim == 9) {
            string metin;
            if (!gecerliMetinOku("Duyuru: ", metin)) {
                return;
            }
            duyuruEkle(katalog, metin);
            cout << "[OK] Duyuru eklendi.\n";
        } else if (secim == 10) duyurulariListele(katalog);
        else if (secim == 11) cout << (kataloguDosyayaYaz(katalog, "kitaplar.txt") ? "[OK] kitaplar.txt yazildi.\n" : "[HATA] Dosya yazilamadi.\n");
        else if (secim == 12 && !dosyaSatirlariniGoster("kitaplar.txt")) cout << "[HATA] Dosya okunamadi. Once kaydedin.\n";
    }
}
