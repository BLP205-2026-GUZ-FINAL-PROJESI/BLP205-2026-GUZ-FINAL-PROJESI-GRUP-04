// MODUL 4 - Graf ve kampus rota analizi
#include "modul4_kampus_rota.h"
#include "girdi_yardimcilari.h"
#include <iomanip>
#include <climits>
using namespace std;

KampusGrafi ornekKampusOlustur() {
    // Mesafeler ornek degerlerdir; gercek kampus olcumu degildir.
    KampusGrafi kampus = {
        {"Merkez Kutuphane", "MYO Bilgisayar Laboratuvari", "Muhendislik Binasi",
         "Ogrenci Isleri", "Yemekhane ve Sosyal Alan", "Konferans Salonu"},
        {{0, 80, 150, 0, 120, 0},
         {80, 0, 60, 100, 0, 0},
         {150, 60, 0, 70, 0, 160},
         {0, 100, 70, 0, 90, 110},
         {120, 0, 0, 90, 0, 75},
         {0, 0, 160, 110, 75, 0}}
    };
    return kampus;
}

static bool gecerliBinaIndisi(int bina) { return bina >= 0 && bina < BINA_SAYISI; }
static void binaListesiniYaz(const KampusGrafi& kampus) {
    bolumBasligiYaz("KAMPUS / BINA LISTESI");
    for (int i = 0; i < BINA_SAYISI; i++) menuSecenegiYaz(i + 1, kampus.binalar[i]);
}

void komsulukMatrisiYaz(const KampusGrafi& kampus) {
    binaListesiniYaz(kampus);
    bolumBasligiYaz("MESAFE MATRISI / METRE");
    cout << "  0 = baglanti yok veya ayni bina\n";
    cout << '+' << string(12, '-') << '+' << string(60, '-') << "+\n";
    cout << "|" << setw(12) << "BINA" << '|';
    for (int i = 0; i < BINA_SAYISI; i++) cout << setw(10) << i + 1;
    cout << "|\n+" << string(12, '-') << '+' << string(60, '-') << "+\n";
    for (int i = 0; i < BINA_SAYISI; i++) {
        cout << '|' << setw(12) << i + 1 << '|';
        for (int j = 0; j < BINA_SAYISI; j++) cout << setw(10) << kampus.matris[i][j];
        cout << "|\n";
    }
    cout << '+' << string(12, '-') << '+' << string(60, '-') << "+\n";
}

int bfs(const KampusGrafi& kampus, int baslangic, int sira[]) {
    if (!gecerliBinaIndisi(baslangic)) {
        return 0;
    }
    bool ziyaretEdildi[BINA_SAYISI] = {};
    int kuyruk[BINA_SAYISI], kuyrukBasi = 0, kuyrukSonu = 0, dugumAdedi = 0;
    kuyruk[kuyrukSonu++] = baslangic;
    ziyaretEdildi[baslangic] = true;
    while (kuyrukBasi < kuyrukSonu) {
        int mevcutBina = kuyruk[kuyrukBasi++];
        sira[dugumAdedi++] = mevcutBina;
        for (int komsuBina = 0; komsuBina < BINA_SAYISI; komsuBina++) {
            if (kampus.matris[mevcutBina][komsuBina] > 0 && !ziyaretEdildi[komsuBina]) {
                ziyaretEdildi[komsuBina] = true;
                kuyruk[kuyrukSonu++] = komsuBina;
            }
        }
    }
    return dugumAdedi;
}

static void dfsOzyinelemeliGez(const KampusGrafi& kampus, int mevcutBina, bool ziyaretEdildi[], int sira[], int& dugumAdedi) {
    ziyaretEdildi[mevcutBina] = true;
    sira[dugumAdedi++] = mevcutBina;
    for (int komsuBina = 0; komsuBina < BINA_SAYISI; komsuBina++) {
        if (kampus.matris[mevcutBina][komsuBina] > 0 && !ziyaretEdildi[komsuBina]) {
            dfsOzyinelemeliGez(kampus, komsuBina, ziyaretEdildi, sira, dugumAdedi);
        }
    }
}

int dfs(const KampusGrafi& kampus, int baslangic, int sira[]) {
    if (!gecerliBinaIndisi(baslangic)) {
        return 0;
    }
    bool ziyaretEdildi[BINA_SAYISI] = {};
    int dugumAdedi = 0;
    dfsOzyinelemeliGez(kampus, baslangic, ziyaretEdildi, sira, dugumAdedi);
    return dugumAdedi;
}

int dijkstra(const KampusGrafi& kampus, int baslangic, int hedef, int rota[], int& dugumAdedi) {
    dugumAdedi = 0;
    if (!gecerliBinaIndisi(baslangic) || !gecerliBinaIndisi(hedef)) {
        return -1;
    }
    int mesafe[BINA_SAYISI], oncekiBina[BINA_SAYISI];
    bool ziyaretEdildi[BINA_SAYISI] = {};
    for (int i = 0; i < BINA_SAYISI; i++) {
        mesafe[i] = INT_MAX;
        oncekiBina[i] = -1;
    }
    mesafe[baslangic] = 0;
    for (int i = 0; i < BINA_SAYISI; i++) {
        int mevcutBina = -1;
        // Henuz kesinlesmemis en yakin binayi sec.
        for (int j = 0; j < BINA_SAYISI; j++) {
            if (!ziyaretEdildi[j] && mesafe[j] != INT_MAX && (mevcutBina == -1 || mesafe[j] < mesafe[mevcutBina])) mevcutBina = j;
        }
        if (mevcutBina == -1) {
            break;
        }
        ziyaretEdildi[mevcutBina] = true;
        if (mevcutBina == hedef) {
            break;
        }
        for (int komsuBina = 0; komsuBina < BINA_SAYISI; komsuBina++) {
            int agirlik = kampus.matris[mevcutBina][komsuBina];
            if (ziyaretEdildi[komsuBina] || agirlik <= 0) {
                continue;
            }
            // Toplam mesafe int sinirini asmamalidir.
            if (mesafe[mevcutBina] > INT_MAX - agirlik) {
                continue;
            }
            int yeniMesafe = mesafe[mevcutBina] + agirlik;
            if (yeniMesafe < mesafe[komsuBina]) {
                mesafe[komsuBina] = yeniMesafe;
                oncekiBina[komsuBina] = mevcutBina;
            }
        }
    }
    if (mesafe[hedef] == INT_MAX) {
        return -1;
    }
    // Onceki dizisi rotayi hedefte baslayarak geriye dogru kurar.
    int tersRota[BINA_SAYISI];
    for (int rotaDugumu = hedef; rotaDugumu != -1; rotaDugumu = oncekiBina[rotaDugumu]) tersRota[dugumAdedi++] = rotaDugumu;
    for (int i = 0; i < dugumAdedi; i++) rota[i] = tersRota[dugumAdedi - 1 - i];
    return mesafe[hedef];
}

static void rotaBilgisiYaz(const KampusGrafi& kampus, const int sira[], int dugumAdedi) {
    for (int i = 0; i < dugumAdedi; i++) {
        if (i > 0) cout << " -> ";
        cout << kampus.binalar[sira[i]];
    }
    cout << '\n';
}

void kampusRotaMenusu(const KampusGrafi& kampus) {
    int secim;
    while (true) {
        menuBasligiYaz("MODUL 4 - KAMPUS ROTA ANALIZI");
        bolumBasligiYaz("GRAF / KOMSULUK MATRISI VE GEZINME");
        menuSecenegiYaz(1, "Komsuluk matrisi (metre)");
        menuSecenegiYaz(2, "BFS      | Genislik oncelikli gezinme");
        menuSecenegiYaz(3, "DFS      | Derinlik oncelikli gezinme");
        menuSecenegiYaz(4, "Dijkstra | En kisa rota");
        cout << string(78, '-') << '\n';
        menuSecenegiYaz(0, "Ana menu");
        cout << '\n';
        if (!tamSayiOku("Secim: ", secim, 0, 4) || secim == 0) {
            return;
        }
        if (secim == 1) {
            komsulukMatrisiYaz(kampus);
            continue;
        }
        binaListesiniYaz(kampus);
        int baslangic, hedef, sira[BINA_SAYISI], dugumAdedi;
        if (!tamSayiOku("Baslangic binasi: ", baslangic, 1, BINA_SAYISI)) {
            return;
        }
        if (secim == 2 || secim == 3) {
            dugumAdedi = secim == 2 ? bfs(kampus, baslangic - 1, sira) : dfs(kampus, baslangic - 1, sira);
            bolumBasligiYaz(secim == 2 ? "BFS / ZIYARET SIRASI" : "DFS / ZIYARET SIRASI");
            cout << (secim == 2 ? "BFS: " : "DFS: ");
            rotaBilgisiYaz(kampus, sira, dugumAdedi);
        } else {
            if (!tamSayiOku("Hedef bina: ", hedef, 1, BINA_SAYISI)) {
                return;
            }
            int mesafe = dijkstra(kampus, baslangic - 1, hedef - 1, sira, dugumAdedi);
            if (mesafe < 0) cout << "Hedefe ulasilamiyor.\n";
            else {
                bolumBasligiYaz("DIJKSTRA / EN KISA ROTA");
                cout << "En kisa rota: ";
                rotaBilgisiYaz(kampus, sira, dugumAdedi);
                cout << "Toplam mesafe: " << mesafe << " m\n";
            }
        }
    }
}
