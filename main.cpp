#include "girdi_yardimcilari.h"
#include "kitap_katalogu.h"
#include "ogrenci_hizmetleri.h"
#include "siralama_arama.h"
#include "kampus_rota.h"
using namespace std;

static void anaMenuyuYaz(const KitapKatalogu& katalog, const OgrenciHizmetleri& hizmetler) {
    menuBasligiYaz("DOGUS UNIVERSITESI | BLP 205 - VERI YAPILARI");
    cout << "KAMPUS KUTUPHANESI VE OGRENCI HIZMETLERI OTOMASYONU\n"
         << "------------------------------------------------------------\n"
         << "Kitap: " << kitapSayisi(katalog) << " | Duyuru: " << duyuruSayisi(katalog)
         << " | Bekleyen talep: " << talepSayisi(hizmetler) << "\n\n"
         << "1. Kitap katalogu ve dosya islemleri\n"
         << "2. Islem gecmisi ve odunc sirasi\n"
         << "3. Siralama ve arama algoritmalari\n"
         << "4. Kampus rota analizi\n0. Cikis\n";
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
