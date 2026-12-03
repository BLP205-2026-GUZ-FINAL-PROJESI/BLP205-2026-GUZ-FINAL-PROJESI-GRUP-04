// ORTAK ALAN - Ana menu ve modul entegrasyonu
#include "girdi_yardimcilari.h"
#include "modul1_kitap_katalogu.h"
#include "modul2_ogrenci_hizmetleri.h"
#include "modul3_siralama_arama.h"
#include "modul4_kampus_rota.h"
using namespace std;

static void anaMenuyuYaz(const KitapKatalogu& katalog, const OgrenciHizmetleri& hizmetler) {
    menuBasligiYaz("DOGUS UNIVERSITESI  /  BLP 205 - VERI YAPILARI  /  GRUP 04");
    cout << "  KAMPUS KUTUPHANESI VE OGRENCI HIZMETLERI OTOMASYONU\n\n";
    tabloCizgisi({22, 22, 24});
    tabloSatiri({22, 22, 24}, {"KITAPLAR", "DUYURULAR", "BEKLEYEN TALEPLER"});
    tabloCizgisi({22, 22, 24});
    tabloSatiri({22, 22, 24}, {to_string(kitapSayisi(katalog)),
                              to_string(duyuruSayisi(katalog)), to_string(talepSayisi(hizmetler))});
    tabloCizgisi({22, 22, 24});
    bolumBasligiYaz("ANA MENU / MODULLER");
    menuSecenegiYaz(1, "MODUL 1 | Kitap katalogu, duyurular ve dosya islemleri");
    menuSecenegiYaz(2, "MODUL 2 | Islem gecmisi (LIFO) ve odunc sirasi (FIFO)");
    menuSecenegiYaz(3, "MODUL 3 | Siralama ve arama algoritmalari");
    menuSecenegiYaz(4, "MODUL 4 | Graf ve kampus rota analizi");
    cout << string(78, '-') << '\n';
    menuSecenegiYaz(0, "Guvenli cikis");
    cout << '\n';
}

int main() {
    KitapKatalogu katalog;
    OgrenciHizmetleri hizmetler;
    KampusGrafi kampus = ornekKampusOlustur();
    ornekKataloguYukle(katalog);
    ornekHizmetleriYukle(hizmetler, katalog);
    int secim;
    // Veri yapilari menu dongusunun disinda tutulur.
    while (true) {
        anaMenuyuYaz(katalog, hizmetler);
        if (!tamSayiOku("Secim: ", secim, 0, 4) || secim == 0) break;
        switch (secim) {
            case 1: katalogMenusu(katalog); break;
            case 2: ogrenciHizmetleriMenusu(hizmetler, katalog); break;
            case 3: siralamaAramaMenusu(katalog); break;
            case 4: kampusRotaMenusu(kampus); break;
        }
        if (!cin) {
            break;
        }
    }
    hizmetleriTemizle(hizmetler);
    kataloguTemizle(katalog);
    cout << "[OK] Bellek temizlendi. Program kapatildi.\n";
    return 0;
}
