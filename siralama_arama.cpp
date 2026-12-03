// MODUL 3 - Siralama ve arama algoritmalari
#include "modul3_siralama_arama.h"
#include "girdi_yardimcilari.h"
#include <climits>
#include <utility>
using namespace std;

Kitap* katalogdanDiziOlustur(const KitapKatalogu& katalog, int& kitapAdedi) {
    kitapAdedi = kitapSayisi(katalog);
    if (kitapAdedi == 0) {
        return nullptr;
    }
    Kitap* dizi = new Kitap[kitapAdedi];
    int i = 0;
    for (KitapDugumu* dugum = katalog.head; dugum != nullptr; dugum = dugum->next) dizi[i++] = dugum->kayit;
    return dizi;
}

void bubbleSort(Kitap dizi[], int kitapAdedi, IslemSayaci& sayac) {
    for (int i = 0; i < kitapAdedi - 1; i++) {
        bool degisti = false;
        for (int j = 0; j < kitapAdedi - i - 1; j++) {
            sayac.karsilastirma++;
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                swap(dizi[j], dizi[j + 1]);
                sayac.takas++;
                degisti = true;
            }
        }
        if (!degisti) {
            break;
        }
    }
}

void insertionSort(Kitap dizi[], int kitapAdedi, IslemSayaci& sayac) {
    for (int i = 1; i < kitapAdedi; i++) {
        Kitap anahtar = dizi[i];
        int j = i - 1;
        while (j >= 0) {
            sayac.karsilastirma++;
            if (dizi[j].sayfaSayisi <= anahtar.sayfaSayisi) {
                break;
            }
            dizi[j + 1] = dizi[j];
            sayac.kaydirma++;
            j--;
        }
        dizi[j + 1] = anahtar;
    }
}
// Orta eleman pivot secilir ve bolme icin sona tasinir.
static int pivotIleBol(Kitap dizi[], int sol, int sag, IslemSayaci& sayac) {
    int orta = sol + (sag - sol) / 2;
    if (orta != sag) {
        swap(dizi[orta], dizi[sag]);
        sayac.takas++;
    }
    int pivot = dizi[sag].id;
    int i = sol - 1;
    for (int j = sol; j < sag; j++) {
        sayac.karsilastirma++;
        if (dizi[j].id < pivot) {
            i++;
            if (i != j) {
                swap(dizi[i], dizi[j]);
                sayac.takas++;
            }
        }
    }
    if (i + 1 != sag) {
        swap(dizi[i + 1], dizi[sag]);
        sayac.takas++;
    }
    return i + 1;
}

void quickSort(Kitap dizi[], int sol, int sag, IslemSayaci& sayac) {
    if (sol >= sag) {
        return;
    }
    int pivotIndisi = pivotIleBol(dizi, sol, sag, sayac);
    quickSort(dizi, sol, pivotIndisi - 1, sayac);
    quickSort(dizi, pivotIndisi + 1, sag, sayac);
}

int binarySearch(const Kitap dizi[], int kitapAdedi, int id, int& aramaAdimi) {
    int sol = 0, sag = kitapAdedi - 1;
    aramaAdimi = 0;
    while (sol <= sag) {
        int orta = sol + (sag - sol) / 2;
        aramaAdimi++;
        if (dizi[orta].id == id) {
            return orta;
        }
        if (dizi[orta].id < id) sol = orta + 1;
        else sag = orta - 1;
    }
    return -1;
}

void siralamaAramaMenusu(const KitapKatalogu& katalog) {
    int secim;
    while (true) {
        menuBasligiYaz("MODUL 3 - SIRALAMA VE ARAMA");
        bolumBasligiYaz("SIRALAMA / DINAMIK DIZI");
        menuSecenegiYaz(1, "Bubble Sort     | Sayfa sayisi");
        menuSecenegiYaz(2, "Insertion Sort  | Sayfa sayisi");
        menuSecenegiYaz(3, "Quick Sort      | Kitap ID");
        bolumBasligiYaz("ARAMA / SIRALI DIZI");
        menuSecenegiYaz(4, "Binary Search   | Kitap ID");
        cout << string(78, '-') << '\n';
        menuSecenegiYaz(0, "Ana menu");
        cout << '\n';
        if (!tamSayiOku("Secim: ", secim, 0, 4) || secim == 0) {
            return;
        }
        int kitapAdedi;
        Kitap* dizi = katalogdanDiziOlustur(katalog, kitapAdedi);
        if (kitapAdedi == 0) {
            cout << "Katalog bos.\n";
            continue;
        }
        IslemSayaci sayac;
        // Menu secimine gore ilgili algoritmayi calistir.
        switch (secim) {
        case 1:
            bubbleSort(dizi, kitapAdedi, sayac);
            break;
        case 2:
            insertionSort(dizi, kitapAdedi, sayac);
            break;
        case 3:
            quickSort(dizi, 0, kitapAdedi - 1, sayac);
            break;
        case 4: {
            int id, aramaAdimi;
            if (!tamSayiOku("Aranan kitap ID: ", id, 1, INT_MAX)) {
                delete[] dizi;
                return;
            }
            quickSort(dizi, 0, kitapAdedi - 1, sayac);
            int bulunanIndis = binarySearch(dizi, kitapAdedi, id, aramaAdimi);
            bolumBasligiYaz("BINARY SEARCH / ARAMA SONUCU");
            if (bulunanIndis == -1) cout << "Kitap bulunamadi.\n";
            else {
                cout << "Kitap bulundu: " << id << " (indis: " << bulunanIndis << ")\n";
                kitapTabloBasligiYaz();
                kitapTabloSatiriYaz(dizi[bulunanIndis]);
                kitapTabloSonuYaz();
            }
            cout << "Arama adim sayisi: " << aramaAdimi << '\n';
            break;
        }
        }
        // Ilk uc secenek icin ortak siralama sonucunu goster.
        if (secim != 4) {
            bolumBasligiYaz(secim == 1 ? "BUBBLE SORT / SAYFA (ARTAN)" :
                            secim == 2 ? "INSERTION SORT / SAYFA (ARTAN)" : "QUICK SORT / ID (ARTAN)");
            kitapTabloBasligiYaz();
            for (int i = 0; i < kitapAdedi; i++) kitapTabloSatiriYaz(dizi[i]);
            kitapTabloSonuYaz();
            bolumBasligiYaz("ALGORITMA PERFORMANSI");
            cout << "Kitap adedi: " << kitapAdedi << '\n';
            cout << "Karsilastirma: " << sayac.karsilastirma << '\n';
            if (secim == 2) cout << "Kaydirma: " << sayac.kaydirma << '\n';
            else cout << "Takas: " << sayac.takas << '\n';
        }
        delete[] dizi;
    }
}
