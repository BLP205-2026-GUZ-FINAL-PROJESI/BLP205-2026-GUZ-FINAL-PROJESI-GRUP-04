// MODUL 3 - Siralama ve arama algoritmalari
#ifndef SIRALAMA_ARAMA_H
#define SIRALAMA_ARAMA_H
#include "modul1_kitap_katalogu.h"
struct IslemSayaci {
    long long karsilastirma = 0;
    long long takas = 0;
    long long kaydirma = 0;
};
Kitap* katalogdanDiziOlustur(const KitapKatalogu& katalog, int& kitapAdedi);
void bubbleSort(Kitap dizi[], int kitapAdedi, IslemSayaci& sayac);
void insertionSort(Kitap dizi[], int kitapAdedi, IslemSayaci& sayac);
void quickSort(Kitap dizi[], int sol, int sag, IslemSayaci& sayac);
int binarySearch(const Kitap dizi[], int kitapAdedi, int id, int& aramaAdimi);
void siralamaAramaMenusu(const KitapKatalogu& katalog);
#endif
