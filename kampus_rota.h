// MODUL 4 - Graf ve kampus rota analizi
#ifndef KAMPUS_ROTA_H
#define KAMPUS_ROTA_H
#include <string>
const int BINA_SAYISI = 6;
struct KampusGrafi {
    std::string binalar[BINA_SAYISI];
    int matris[BINA_SAYISI][BINA_SAYISI];
};
KampusGrafi ornekKampusOlustur();
void komsulukMatrisiYaz(const KampusGrafi& kampus);
int bfs(const KampusGrafi& kampus, int baslangic, int sira[]);
int dfs(const KampusGrafi& kampus, int baslangic, int sira[]);
int dijkstra(const KampusGrafi& kampus, int baslangic, int hedef, int rota[], int& dugumAdedi);
void kampusRotaMenusu(const KampusGrafi& kampus);
#endif
