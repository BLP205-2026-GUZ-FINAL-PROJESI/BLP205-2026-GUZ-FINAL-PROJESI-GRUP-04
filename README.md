# Kampus Kutuphanesi ve Ogrenci Hizmetleri Otomasyonu

BLP 205 - Veri Yapilari | Final Projesi | 2026-2027 Guz Donemi  
Dogus Universitesi MYO - Bilgisayar Programciligi  
Grup No: 04

[GitHub deposu](https://github.com/BLP205-2026-GUZ-FINAL-PROJESI/BLP205-2026-GUZ-FINAL-PROJESI-GRUP-04)

## Projenin Amaci

Kampus kutuphanesinin kitap katalogunu, duyuru panosunu, islem gecmisini ve odunc kitap bekleme sirasini yoneten; kitap siralama, arama ve kampus rota analizi yapabilen menu tabanli bir C++ konsol uygulamasidir.

## Grup Uyeleri

| No | Ad Soyad | Ogrenci No | GitHub | Modul |
|---|---|---|---|---|
| 1 | Emre Dinçer | 202307012171 | emredincer | Modul 1 ve 3 |
| 2 | Yağız Özcan | 202507012035 | Ozcan446 | Modul 2 ve 4 |

Ogretim elemaninin onayiyla proje iki kisilik grup olarak yurutulmektedir. Ayrintili sorumluluklar ve gerceklesen katki kayitlari icin [GOREV_DAGILIMI.md](GOREV_DAGILIMI.md) dosyasina bakilabilir.

## Kullanilan Veri Yapilari ve Moduller

- **Modul 1 - Bagli Listeler ve Dosya Islemleri:** Kitap katalogu icin cift yonlu dogrusal bagli liste, duyurular icin tek yonlu dairesel bagli liste. Basa, sona ve araya ekleme, silme, ileri/geri listeleme, istatistik, sayfa filtresi ve metin dosyasina yazma/okuma.
- **Modul 2 - Yigin ve Kuyruk:** Bagli liste tabanli Stack (Push, Pop, Peek ve LIFO listeleme) ve Queue (Enqueue, Dequeue ve FIFO listeleme). Ogrenci numarasi, ad-soyad ve kitap bilgileri tutulur.
- **Modul 3 - Siralama ve Arama:** Katalogdan olusturulan dizi uzerinde sayfa sayisina gore Bubble Sort ve Insertion Sort, ID'ye gore Quick Sort ve Binary Search. Karsilastirma, takas, kaydirma ve arama adimlari gosterilir.
- **Modul 4 - Graf ve Kampus Rota Analizi:** Alti kampus birimi icin iki boyutlu komsuluk matrisi, BFS, DFS ve Dijkstra ile en kisa rota.

## Derleme ve Calistirma

C++11 veya uzerini destekleyen g++ derleyicisi gerekir. Harici kutuphane gerekmez. Terminali `main.cpp` dosyasinin bulundugu proje klasorunde acin.

### Windows - Hazir EXE

Bu arayuz revizyonunda eski EXE kaldirildi; guncel kaynaklardan yeniden olusturulmalidir. Windows uzerinde g++ kurulu iken `EXE_OLUSTUR.cmd` dosyasina cift tiklayin. Betik derleme sonrasinda programi da acar. Betik ayni kaynak kodlarini derleyerek `kutuphane.exe` olusturur. Derleyici kutuphaneleri statik baglanir; hedef Windows sisteminde calistirma kontrolu yapilmalidir. Kaynak kodlari degistiginde EXE yeniden derlenmelidir. EXE, kaynak kodunun yerine gecmez.

### Windows (CMD)

MSYS2 varsayilan konumda kuruluysa ve g++ PATH uzerinde bulunmuyorsa ilk komutu uygulayin:

```cmd
set "PATH=C:\msys64\ucrt64\bin;%PATH%"
g++ -std=c++11 -Wall -Wextra -Wpedantic -Werror main.cpp modul1_kitap_katalogu.cpp modul2_ogrenci_hizmetleri.cpp modul3_siralama_arama.cpp modul4_kampus_rota.cpp -o kutuphane.exe
kutuphane.exe
```

PowerShell uzerinde EXE dosyasi `.\kutuphane.exe` komutuyla acilir. PATH gerekiyorsa `$env:Path = "C:\msys64\ucrt64\bin;$env:Path"` kullanilir.

### Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic -Werror main.cpp modul1_kitap_katalogu.cpp modul2_ogrenci_hizmetleri.cpp modul3_siralama_arama.cpp modul4_kampus_rota.cpp -o kutuphane
./kutuphane
```

## Menu Ozeti

| Ana menu | Alt menu islemleri |
|---|---|
| 1 - Kitap katalogu ve dosya islemleri | 1-3 ekleme, 4 silme, 5-6 listeleme, 7 analiz, 8 filtre, 9-10 duyuru, 11-12 dosya |
| 2 - Islem gecmisi ve odunc sirasi | 1 Push, 2 Pop, 3 Peek, 4 yigin listeleme, 5 Enqueue, 6 Dequeue, 7 kuyruk listeleme |
| 3 - Siralama ve arama | 1 Bubble Sort, 2 Insertion Sort, 3 Quick Sort, 4 Binary Search |
| 4 - Kampus rota analizi | 1 komsuluk matrisi, 2 BFS, 3 DFS, 4 Dijkstra |
| 0 - Cikis | Dinamik bellek temizlenir ve program kapanir |

Her alt menude 0 ana menuye doner. Baslangicta 6 kitap, 2 duyuru ve 2 ogrenci talebi yuklenir.

## Ornek Kullanim

Her ornek, ana menuden baslayan bagimsiz bir kullanimdir.

| Giris sirasi | Islem ve beklenen sonuc |
|---|---|
| 1, 5 | Kitaplar ileri yonde listelenir. |
| 1, 7 | Baslangic katalogunda 6 kitap, 1890 sayfa, 315.00 ortalama. |
| 2, 7 | Bekleyen ogrenciler FIFO sirasiyla listelenir. |
| 3, 4, 104 | ID 104 bulunur; arama 3 adim surer. |
| 4, 4, 1, 6 | Merkez Kutuphane -> Yemekhane ve Sosyal Alan -> Konferans Salonu; 195 m. |

[Ekran goruntuleri](ekran_goruntuleri/) klasorunde guncel Linux konsol ciktisindan olusturulan onizlemeler bulunur. Bunlar Windows ekran goruntusu degildir. Onceki ekran goruntuleri `ekran_goruntuleri/v9_eski/` klasorunde korunur.

## Kaynak Dosyalari

| Dosya | Gorev |
|---|---|
| `main.cpp` | Ana menu, entegrasyon ve bellek temizligi |
| `modul1_kitap_katalogu.cpp/.h` | Modul 1 |
| `modul2_ogrenci_hizmetleri.cpp/.h` | Modul 2 |
| `modul3_siralama_arama.cpp/.h` | Modul 3 |
| `modul4_kampus_rota.cpp/.h` | Modul 4 |
| `girdi_yardimcilari.h` | Ortak girdi kontrolleri ve konsol gorunumu |

## Arayuz revizyonu

Kaynak dosyalarina modul numaralari eklendi. Fonksiyon isimleri, menu secim numaralari, veri yapilari ve algoritmalar korundu. Kitaplar, duyurular, islem gecmisi ve odunc talepleri hizali tablolarda; rota ve algoritma sonuclari ayri basliklarla gosterilir. Uzun alanlar kesilmeden alt satirlara aktarilir. Ortak gorunum yardimcilari `girdi_yardimcilari.h` dosyasindadir. ASCII cerceveler kullanilir; terminal renk veya harici arayuz kutuphanesi gerektirmez. Unicode genislikleri terminale gore farklilik gosterebilir.

## Kitap katalogu girdi iyilestirmesi

Modul 1 menusu kitap ekleme, silme, listeleme ve kayit islemlerini acikca belirtir. Menu numaralari degismedi.

- Kullanilan ID girilirse mevcut kitap gosterilir; yeni ID istenir. Yeni ID alaninda 0 islemi iptal eder.
- Kitap adi ve yazar adi birlikte eslesirse farkli ID olsa bile kayit reddedilir ve mevcut kitap gosterilir. Sadece kitap adi veya sadece yazar adi eslesmesi kaydi engellemez. Farkli baskilar icin ayri kayit tutulmaz.
- Kitap ve yazar adlarinda bosluk, tab ve tekrarli alt cizgiler tek `_` haline getirilir; basta/sonda ayirici kalmaz. Ornegin `Veri Yapilari` -> `Veri_Yapilari`. Bu kural ornek kitaplara ve uc ekleme fonksiyonuna da uygulanir. ASCII ve Turkce harflerde buyuk/kucuk harf farki (i/I/İ/ı dahil) tekrar kontrolunde yok sayilir; tam Unicode normalizasyonu yapilmaz.
- Bos veya sadece ayiricidan olusan adlar, kontrol karakterleri ve `|` kabul edilmez. Orijinal 120 bayt siniri korunur. Duyuru ve islem aciklamalari ile ogrenci adlari degistirilmez.
- Dosya kaydi ayni `ID|Kitap_Adi|Yazar_Adi|Sayfa` bicimini kullanir. Eski kayitlar kendiliginden degistirilmez; yeniden kaydetmek gerekir.

Guncel dogrulama: C++11/GCC ile 17 fonksiyon test grubu ve 16 konsol senaryosu calistirildi. Kayitlar `testler/katalog_revize_linux/` altindadir. Asagidaki arayuz revizyonu ve V9 kayitlari eski surumlere aittir. Windows calistirma testi yapilmadi.

## Testler

Arayuz revizyonunda uygulama ve uc test programi C++11/GCC ile uyarilar hata kabul edilerek derlendi; 16 fonksiyon test grubu ve 13 konsol senaryosu gecti. Eski surumle islem metrikleri, hata mesajlari ve kaydedilen dosya baytlari karsilastirildi. Uzun metin ve Turkce UTF-8 girdi kontrolu de yapildi. Clang ASan/UBSan denetimlerinde hata raporlanmadi. Onceki arayuz kayitlari [testler/ui_revize_linux/](testler/ui_revize_linux/) klasorundedir. Windows calistirma testi yapilmadi.

Onceki V9 Linux dogrulamasinda 8 ortak, 4 Modul 1/3 ve 4 Modul 2/4 fonksiyon test grubu; 13 konsol senaryosu ve 36 Dijkstra rota sorgusu basarilidir. V9 Linux ASan/UBSan denetiminde hata raporlanmamistir. Girdiler, beklenen ve gerceklesen sonuclar [TEST_SENARYOLARI.md](TEST_SENARYOLARI.md) dosyasinda; ham kayitlar [testler/v9_linux/](testler/v9_linux/) klasorundedir. Onceki Windows test kayitlari V8 ve onceki surumlere aittir.

Ortak test programi (Linux):

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic -Werror -I. testler/test.cpp modul1_kitap_katalogu.cpp modul2_ogrenci_hizmetleri.cpp modul3_siralama_arama.cpp modul4_kampus_rota.cpp -o test_program
./test_program
```

Windows CMD'de cikti adi `test_program.exe` olarak verilir ve `test_program.exe` ile calistirilir. Ek modul testlerinin derleme komutlari [testler/OKU.md](testler/OKU.md) dosyasindadir. Testler ayri programlardir; uygulamayla ayni derleme komutuna eklenmez. `NDEBUG` kullanilmaz.

## Bilinen Sinirliliklar ve Notlar

- Kampus modeli yonergedeki alti birimi kullanir. Mesafeler ornek test degerleridir; gercek kampus olcumu degildir. Graf yonsuz ve pozitif agirliklidir; 0 baglanti olmadigini veya ayni binayi belirtir. Bina numaralari 1-6, dizi indisleri 0-5 arasindadir.
- Kitaplar her oturumda ornek verilerle baslar. Dosyaya yazma `kitaplar.txt` dosyasini `ID|ad|yazar|sayfa` biciminde olusturur; okuma satirlari ekranda gosterir, katalogu yeniden yuklemez. Duyuru ve talepler oturum disinda saklanmaz.
- Siralamalar katalogun kopyasi olan dizi uzerinde yapilir. Quick Sort orta indisteki elemani pivot secer. Sayaclar anahtar karsilastirmalarini, gercek takaslari ve saga kaydirmalari sayar. Quick Sort en kotu durumda O(n^2) calisabilir.
- Odunc talebi katalogdaki kitap bilgilerini saklar. Kitap silinirse veya bilgileri degisirse eski talep kapatilir. Tamamen ayni alanlarla yeniden eklenen kayit ayni kitap sayilir. Gercek odunc envanteri veya kimlik dogrulamasi yoktur.
- C++ kaynak kodu, yorumlar ve sabit konsol mesajlari ASCII karakterlerden olusur. Kullanici metninin gorunumu terminal kodlamasina baglidir.
