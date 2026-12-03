// MODUL 2 - Islem gecmisi (Stack) ve odunc sirasi (Queue)
#include "modul2_ogrenci_hizmetleri.h"
#include "girdi_yardimcilari.h"
#include <climits>
using namespace std;

void push(OgrenciHizmetleri& hizmetler, const string& aciklama) {
    hizmetler.top = new IslemDugumu{aciklama, hizmetler.top};
}

bool pop(OgrenciHizmetleri& hizmetler, string& aciklama) {
    if (hizmetler.top == nullptr) {
        return false;
    }
    IslemDugumu* silinecekDugum = hizmetler.top;
    aciklama = silinecekDugum->aciklama;
    hizmetler.top = silinecekDugum->next;
    delete silinecekDugum;
    return true;
}

bool peek(const OgrenciHizmetleri& hizmetler, string& aciklama) {
    if (hizmetler.top == nullptr) {
        return false;
    }
    aciklama = hizmetler.top->aciklama;
    return true;
}

void yiginiListele(const OgrenciHizmetleri& hizmetler) {
    if (hizmetler.top == nullptr) {
        cout << "Yigin bos.\n";
        return;
    }
    bolumBasligiYaz("ISLEM GECMISI / LIFO (SON GIREN ILK CIKAR)");
    tabloCizgisi({10, 61});
    tabloSatiri({10, 61}, {"SIRA", "ISLEM ACIKLAMASI"});
    tabloCizgisi({10, 61});
    int sira = 1;
    for (IslemDugumu* dugum = hizmetler.top; dugum != nullptr; dugum = dugum->next)
        tabloSatiri({10, 61}, {to_string(sira++), dugum->aciklama});
    tabloCizgisi({10, 61});
}

void enqueue(OgrenciHizmetleri& hizmetler, const OduncTalebi& talep) {
    TalepDugumu* yeniDugum = new TalepDugumu{talep, nullptr};
    if (hizmetler.rear == nullptr) hizmetler.front = yeniDugum;
    else hizmetler.rear->next = yeniDugum;
    hizmetler.rear = yeniDugum;
}

bool dequeue(OgrenciHizmetleri& hizmetler, OduncTalebi& talep) {
    if (hizmetler.front == nullptr) {
        return false;
    }
    TalepDugumu* silinecekDugum = hizmetler.front;
    talep = silinecekDugum->kayit;
    hizmetler.front = silinecekDugum->next;
    // Son eleman da ciktiysa kuyrugun iki ucu bos olmalidir.
    if (hizmetler.front == nullptr) hizmetler.rear = nullptr;
    delete silinecekDugum;
    return true;
}

static void talepBilgisiYaz(const OduncTalebi& talep) {
    cout << talep.ogrenciNo << " | " << talep.adSoyad << " | Kitap " << talep.kitapId << " - " << talep.kitapAdi << '\n';
}

void kuyruguListele(const OgrenciHizmetleri& hizmetler) {
    if (hizmetler.front == nullptr) {
        cout << "Kuyruk bos.\n";
        return;
    }
    bolumBasligiYaz("ODUNC SIRASI / FIFO (ILK GIREN ILK CIKAR)");
    tabloCizgisi({5, 12, 19, 10, 16});
    tabloSatiri({5, 12, 19, 10, 16}, {"SIRA", "OGRENCI NO", "AD SOYAD", "KITAP ID", "KITAP ADI"});
    tabloCizgisi({5, 12, 19, 10, 16});
    int sira = 1;
    for (TalepDugumu* dugum = hizmetler.front; dugum != nullptr; dugum = dugum->next) {
        const OduncTalebi& talep = dugum->kayit;
        tabloSatiri({5, 12, 19, 10, 16}, {to_string(sira++), talep.ogrenciNo,
                    talep.adSoyad, to_string(talep.kitapId), talep.kitapAdi});
    }
    tabloCizgisi({5, 12, 19, 10, 16});
}

int talepSayisi(const OgrenciHizmetleri& hizmetler) {
    int adet = 0;
    for (TalepDugumu* dugum = hizmetler.front; dugum != nullptr; dugum = dugum->next) adet++;
    return adet;
}

void hizmetleriTemizle(OgrenciHizmetleri& hizmetler) {
    string aciklama;
    OduncTalebi talep;
    while (pop(hizmetler, aciklama)) {}
    while (dequeue(hizmetler, talep)) {}
}

void ornekHizmetleriYukle(OgrenciHizmetleri& hizmetler, const KitapKatalogu& katalog) {
    KitapDugumu* kitapDugumu = kitapIdIleBul(katalog, 104);
    if (kitapDugumu != nullptr) enqueue(hizmetler, {"2026001", "Ayse Demir", kitapDugumu->kayit.id, kitapDugumu->kayit.kitapAdi,
                                             kitapDugumu->kayit.yazarAdi, kitapDugumu->kayit.sayfaSayisi});
    kitapDugumu = kitapIdIleBul(katalog, 102);
    if (kitapDugumu != nullptr) enqueue(hizmetler, {"2026002", "Can Aydin", kitapDugumu->kayit.id, kitapDugumu->kayit.kitapAdi,
                                             kitapDugumu->kayit.yazarAdi, kitapDugumu->kayit.sayfaSayisi});
    push(hizmetler, "Ornek katalog ve ogrenci talepleri yuklendi.");
}
// false donusu girdi akisinin sona erdigini belirtir.
static bool talepEklemeIslemi(OgrenciHizmetleri& hizmetler, const KitapKatalogu& katalog) {
    if (katalog.head == nullptr) {
        cout << "Katalog bos. Talep eklenemez.\n";
        return true;
    }
    OduncTalebi talep;
    while (true) {
        if (!gecerliMetinOku("Ogrenci numarasi: ", talep.ogrenciNo)) {
            return false;
        }
        if (talep.ogrenciNo.find_first_not_of("0123456789") == string::npos) {
            break;
        }
        cout << "[HATA] Ogrenci numarasi sadece rakamlardan olusmalidir.\n";
    }
    if (!gecerliMetinOku("Ad soyad: ", talep.adSoyad)) {
        return false;
    }
    kitaplariListele(katalog, false);
    if (!tamSayiOku("Talep edilen kitap ID: ", talep.kitapId, 1, INT_MAX)) {
        return false;
    }
    KitapDugumu* kitap = kitapIdIleBul(katalog, talep.kitapId);
    if (kitap == nullptr) {
        cout << "Kitap bulunamadi.\n";
        return true;
    }
    talep.kitapAdi = kitap->kayit.kitapAdi;
    talep.yazarAdi = kitap->kayit.yazarAdi;
    talep.sayfaSayisi = kitap->kayit.sayfaSayisi;
    enqueue(hizmetler, talep);
    push(hizmetler, "Talep eklendi: " + talep.ogrenciNo + " - " + talep.kitapAdi);
    cout << "[OK] Talep siraya eklendi.\n";
    return true;
}

static void siradakiTalebiIsle(OgrenciHizmetleri& hizmetler, const KitapKatalogu& katalog) {
    OduncTalebi talep;
    if (dequeue(hizmetler, talep)) {
        cout << "Siradan cikan talep: ";
        talepBilgisiYaz(talep);
        KitapDugumu* kitap = kitapIdIleBul(katalog, talep.kitapId);
        if (kitap == nullptr) {
            cout << "Kitap artik katalogda degil. Talep kapatildi.\n";
            push(hizmetler, "Kitap bulunamadigi icin talep kapatildi: " + talep.ogrenciNo);
        } else if (kitap->kayit.kitapAdi != talep.kitapAdi ||
                   kitap->kayit.yazarAdi != talep.yazarAdi ||
                   kitap->kayit.sayfaSayisi != talep.sayfaSayisi) {
            cout << "Kitap bilgileri degismis. Talep kapatildi.\n";
            push(hizmetler, "Kitap bilgileri degistigi icin talep kapatildi: " + talep.ogrenciNo);
        } else {
            push(hizmetler, "Talep islendi: " + talep.ogrenciNo + " - " + talep.kitapAdi);
        }
    } else cout << "Kuyruk bos.\n";
}

void ogrenciHizmetleriMenusu(OgrenciHizmetleri& hizmetler, const KitapKatalogu& katalog) {
    int secim;
    while (true) {
        menuBasligiYaz("MODUL 2 - ISLEM GECMISI VE ODUNC SIRASI");
        bolumBasligiYaz("YIGIN / STACK (LIFO)");
        menuSecenegiYaz(1, "Islem ekle (Push)");
        menuSecenegiYaz(2, "Son islemi cikar (Pop)");
        menuSecenegiYaz(3, "Son islemi goster (Peek)");
        menuSecenegiYaz(4, "Yigini listele");
        bolumBasligiYaz("KUYRUK / QUEUE (FIFO)");
        menuSecenegiYaz(5, "Ogrenci talebi ekle (Enqueue)");
        menuSecenegiYaz(6, "Siradaki talebi al (Dequeue)");
        menuSecenegiYaz(7, "Kuyrugu listele");
        cout << string(78, '-') << '\n';
        menuSecenegiYaz(0, "Ana menu");
        cout << '\n';
        if (!tamSayiOku("Secim: ", secim, 0, 7) || secim == 0) {
            return;
        }
        string aciklama;
        if (secim == 1) {
            if (!gecerliMetinOku("Islem aciklamasi: ", aciklama)) {
                return;
            }
            push(hizmetler, aciklama);
            cout << "[OK] Islem eklendi.\n";
        } else if (secim == 2) {
            if (pop(hizmetler, aciklama)) cout << "Cikarilan islem: " << aciklama << '\n';
            else cout << "Yigin bos.\n";
        } else if (secim == 3) {
            if (peek(hizmetler, aciklama)) cout << "En ustteki islem: " << aciklama << '\n';
            else cout << "Yigin bos.\n";
        } else if (secim == 4) yiginiListele(hizmetler);
        else if (secim == 5) {
            if (!talepEklemeIslemi(hizmetler, katalog)) {
                return;
            }
        } else if (secim == 6) {
            siradakiTalebiIsle(hizmetler, katalog);
        } else if (secim == 7) kuyruguListele(hizmetler);
    }
}
