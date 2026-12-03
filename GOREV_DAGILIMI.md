# Görev Dağılımı

**Ders:** BLP 205 - Veri Yapıları  
**Proje:** Kampüs Kütüphanesi ve Öğrenci Hizmetleri Otomasyonu  
**Grup No:** 04  
**GitHub:** [Grup 04](https://github.com/BLP205-2026-GUZ-FINAL-PROJESI/BLP205-2026-GUZ-FINAL-PROJESI-GRUP-04)

Öğretim elemanının onayıyla proje iki kişilik grup olarak yürütülmektedir. Dört modülün sorumlulukları aşağıdaki şekilde paylaşılmıştır. Bu dağılım, modül sahipliğini ve sunum sorumluluğunu belirtir; bireysel kod yazımı ve commit kayıtları gerçekleşen katkılara göre belgelenir.

## 1. Grup üyeleri

| Öğrenci | Öğrenci numarası | GitHub kullanıcı adı | Sorumluluk |
|---|---|---|---|
| Emre Dinçer | 202307012171 | emredincer | Modül 1 ve Modül 3 |
| Yağız Özcan | 202507012035 | - | Modül 2 ve Modül 4 |

## 2. Emre Dinçer – Modül 1 ve Modül 3

### Modül 1 – Bağlı listeler ve dosya işlemleri

**Kaynak dosyaları:** `kitap_katalogu.cpp`, `kitap_katalogu.h`

| Görev | İlgili fonksiyonlar |
|---|---|
| Kitap kaydı ve çift yönlü liste | `gecerliYeniKitap`, `kitapIdIleBul`, `kitabiBasaEkle`, `kitabiSonaEkle`, `kitabiOnceyeEkle`, `kitabiSil` |
| Listeleme ve katalog analizi | `kitaplariListele`, `kitapBilgisiYaz`, `kitapSayisi`, `kataloguAnalizEt`, `sayfaEsiginiAsanlariListele` |
| Dairesel duyuru listesi | `duyuruEkle`, `duyurulariListele`, `duyuruSayisi` |
| Dosya işlemleri | `kataloguDosyayaYaz`, `dosyaSatirlariniGoster` |
| Başlangıç verileri, menü ve bellek | `ornekKataloguYukle`, `kitapBilgisiOku`, `kitapEklemeIslemi`, `katalogMenusu`, `kataloguTemizle` |

### Modül 3 – Sıralama ve arama algoritmaları

**Kaynak dosyaları:** `siralama_arama.cpp`, `siralama_arama.h`

| Görev | İlgili fonksiyonlar |
|---|---|
| Kataloğun diziye aktarılması | `katalogdanDiziOlustur` |
| Sayfa sayısına göre sıralama | `bubbleSort`, `insertionSort` |
| ID'ye göre sıralama ve pivot seçimi | `quickSort`, `pivotIleBol` |
| ID ile ikili arama | `binarySearch` |
| Algoritma sayaçları, menü ve dizi temizliği | `IslemSayaci` (veri yapısı), `siralamaAramaMenusu` |

**Test ve sunum sorumluluğu:** Başa, sona ve araya ekleme; ilk, orta ve son düğümü silme; ileri/geri listeleme; boş katalog; duyuru listesi; dosya işlemleri; üç sıralama algoritması ve sayaçları; bulunan/bulunamayan ID; sıralı, eşit sayfalı ve tek elemanlı veri.

**V9 iyileştirme kapsamı:** Ortak metin doğrulaması, dosya okuma hata kontrolü ve Quick Sort orta indis pivotu. İlgili modül test dosyası: `testler/test_emre.cpp`.

## 3. Yağız Özcan – Modül 2 ve Modül 4

### Modül 2 – Yığın (Stack) ve kuyruk (Queue)

**Kaynak dosyaları:** `ogrenci_hizmetleri.cpp`, `ogrenci_hizmetleri.h`

| Görev | İlgili fonksiyonlar |
|---|---|
| Bağlı liste tabanlı yığın ve LIFO | `push`, `pop`, `peek`, `yiginiListele` |
| Bağlı liste tabanlı kuyruk ve FIFO | `enqueue`, `dequeue`, `kuyruguListele`, `talepSayisi` |
| Öğrenci ve kitap talebi kontrolü | `talepEklemeIslemi`, `siradakiTalebiIsle`, `talepBilgisiYaz` |
| Başlangıç verileri, menü ve bellek | `ornekHizmetleriYukle`, `ogrenciHizmetleriMenusu`, `hizmetleriTemizle` |

### Modül 4 – Graf ve kampüs rota analizi

**Kaynak dosyaları:** `kampus_rota.cpp`, `kampus_rota.h`

| Görev | İlgili fonksiyonlar |
|---|---|
| Kampüs modeli ve komşuluk matrisi | `ornekKampusOlustur`, `komsulukMatrisiYaz` |
| Genişlik öncelikli gezinme | `bfs` |
| Derinlik öncelikli gezinme | `dfs`, `dfsOzyinelemeliGez` |
| En kısa rota ve mesafe | `dijkstra`, `rotaBilgisiYaz` |
| Bina seçimi, indis kontrolü ve menü | `gecerliBinaIndisi`, `binaListesiniYaz`, `kampusRotaMenusu` |

**Test ve sunum sorumluluğu:** Push, Pop, Peek; LIFO/FIFO; boş ve tek elemanlı yapılar; pointer uçları; geçersiz öğrenci numarası; bulunamayan, silinen veya bilgileri değişen kitap; menü geçişleri; matris, BFS/DFS ziyaret sıraları, Dijkstra rotası, geçersiz indis ve bağlantısız graf.

**V9 iyileştirme kapsamı:** Kitap talebinin katalogla tutarlılığı, öğrenci numarasının yeniden sorulması ve BFS/DFS ziyaret sırası testleri. İlgili modül test dosyası: `testler/test_yagiz.cpp`.

## 4. Ortak görevler

| Dosya veya alan | Sorumluluk |
|---|---|
| `main.cpp` | Ana menü, `main`, `anaMenuyuYaz`, modüllerin entegrasyonu ve güvenli çıkış |
| `girdi_yardimcilari.h` | `tamSayiOku`, `gecerliMetin`, `gecerliMetinOku`, `menuBasligiYaz` |
| `testler/test.cpp` | Ortak fonksiyon, bellek temizleme ve entegrasyon testleri |
| `README.md`, `GOREV_DAGILIMI.md`, `TEST_SENARYOLARI.md` | Proje açıklaması, sorumluluklar ve test sonuçları |
| Sunum | Her öğrencinin kendi modüllerini göstermesi ve kod akışını açıklaması |

## 5. Teknik test sonuçları

Güncel V9 Linux sonuçları:

| Test kapsamı | Sonuç | Kanıt |
|---|---|---|
| Modül 1 ve 3 ek fonksiyon testleri | 4/4 başarılı | `testler/v9_linux/test_emre_sonuc.txt` |
| Modül 2 ve 4 ek fonksiyon testleri | 4/4 başarılı | `testler/v9_linux/test_yagiz_sonuc.txt` |
| Ortak fonksiyon testleri | 8/8 başarılı | `testler/v9_linux/test_sonuc.txt` |
| Konsol senaryoları | 13/13 başarılı | `testler/v9_linux/` |
| Dijkstra rota sorguları | 36/36 başarılı (ortak testler içinde) | `testler/v9_linux/test_sonuc.txt` |

Ayrıntılı girdiler, beklenen ve gerçekleşen sonuçlar [TEST_SENARYOLARI.md](TEST_SENARYOLARI.md) dosyasındadır. V9 Linux doğrulaması güncel teknik sonuçtur; önceki Windows sonuçları geçmiş sürümlere aittir.

## 6. Gerçekleşen bireysel katkılar

| Tarih | Öğrenci | Gerçekleşen çalışma | Kanıt |
|---|---|---|---|
| 03.12.2026 | Emre Dinçer | Windows CMD ile temel derleme ve dört modülün testleri | `testler/windows_testleri/` |
| 03.12.2026 | Emre Dinçer | Önceki sürümün ek Windows testleri; Modül 1/3 seti 6/6, Modül 2/4 seti 9/9 | `testler/windows_son_testler/` |

Kaynak kodu, iyileştirmeler, test kodları ve Linux teknik doğrulaması yapay zekâ desteğiyle hazırlanmıştır. Yukarıdaki Windows test çalıştırmaları Emre tarafından gerçekleştirilmiştir. Yağız'ın bağımsız test çalıştırma kaydı ve her iki öğrencinin bireysel kaynak değişikliği/commit kayıtları henüz bildirilmemiştir. Modül bazındaki teknik test sonuçları, tek başına öğrencinin kişisel kod yazımı veya test çalıştırması olarak değerlendirilmez.

Her öğrenci kendi hesabıyla gerçekleştirdiği anlamlı kaynak değişikliklerini, testlerini ve commitlerini tamamladıkça bu bölüme ekler.
