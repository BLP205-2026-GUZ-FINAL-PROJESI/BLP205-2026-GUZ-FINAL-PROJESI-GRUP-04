# Test Senaryoları — Grup 04, V9

V9 C++11 Linux/GCC derlemesi `-Wall -Wextra -Wpedantic -Werror` ile dört programda başarılı. 8 ortak ve 4+4 modül test grubu, 13 konsol senaryosu geçti. Clang ASan/UBSan (sızıntı kontrolü dahil) üç test programı ve 13 konsol senaryosunda hata raporlamadı. Gerçek girdiler ve çıktılar `testler/v9_linux/` altındadır. Bu teknik doğrulama destekli çalışma kapsamında yapılmıştır. V9 doğrulama ortamı Linux/GCC ve Clang’dır. Önceki Windows sonuçları `testler/V8_TEST_KAYITLARI.md` ve ilgili eski çıktı klasörlerinde korunmuştur.

| Senaryo | Girdi / işlem | Beklenen | V9 Linux sonucu |
|---|---|---|---|
| modul1_temel | Başa/sona/araya ekle, iki yön, duyuru, dosya, sil | 9 dosya kaydı, doğru liste sırası ve silme | PASS, önceki çıktıyla aynı |
| modul1_analiz | 6 örnek kitap; 350/410 eşikleri | 1890 sayfa, 315.00 ortalama, eşik filtresi | PASS, aynı |
| modul1_gecersiz | Olmayan dosya, geçersiz ID/sayfa, tekrar ID, olmayan hedef | Kontrollü ret | PASS, aynı |
| modul1_eof | Ekleme sırasında giriş sonu | Ana menü tekrar basılmaz, bellek temizlenir | PASS |
| modul3_temel | Üç sıralama, 104/999 arama, tüm kitapları sil | 14/7 Bubble, 11/7 Insertion, 11/9 Quick; 3 adım arama, boş katalog | PASS |
| modul2_temel | A/B Push, Peek, Pop, FIFO ve menü geçişi | LIFO/FIFO, veriler korunur | PASS, aynı |
| modul2_gecersiz | ABC öğrenci no, geçerli numara, olmayan kitap | Numara tekrar sorulur, kitap reddedilir | PASS |
| modul2_tek_eleman | Boş/tek elemanlı yapılar, 0007 | Sıfırlar korunur, boş yapılar kontrollü | PASS, aynı |
| modul2_silinen_kitap | 104 sil, sıradaki talebi al | Talep kontrollü kapatılır | PASS, aynı |
| modul2_degisen_kitap | 104 sil, aynı adla farklı yazar/sayfa ekle, sıradaki talebi al | Eski talep kapatılır | PASS |
| modul2_bos_katalog | Tüm kitapları sil, talep ekle | Yeni talep reddedilir | PASS, aynı |
| modul4_temel | Matris, BFS/DFS 1, Dijkstra 1→6, aynı hedef, hatalı giriş | 6×6 matris, BFS 1,2,3,5,4,6; DFS 1,2,3,4,5,6; 195 m | PASS, aynı |
| modul4_ters_rota | 6→1 ve alternatif rota, hatalı bina | 195 m, 190 m; hatalı giriş reddedilir | PASS, aynı |

## Doğrudan fonksiyon testleri

| Program | Girdi ve beklenen sonuç | V9 Linux |
|---|---|---|
| test.cpp | 8 grup: bağlı liste, dairesel liste, dosya, FIFO/LIFO, sıralama/arama, graf, 36 rota, temizleme | 8/8 |
| test_emre.cpp | 120 bayt kabul, 121 bayt ve ayıraç reddi; liste bağlantıları; boş/olmayan dosya ve yazma hatası; eşit sayfalar; 1000 sıralı ID 7987 karşılaştırma; boş/tek dizide arama | 4/4 |
| test_yagiz.cpp | Peek top değişmez, FIFO ve boş kuyruk; 6 başlangıçtan BFS ve DFS tam sıra; ters, aynı ve bağlantısız rota | 4/4 |

Önceki V8 Windows sonucu Emre tarafından alınmış 15/15 betik kontrolüdür. V9 için isteğe bağlı ek Windows doğrulamasında beklenen özet 7/7 ve 10/10’dur (13 konsol senaryosu + iki ortak test çalıştırması + iki modül test çalıştırması). Bunlar beklenen değerlerdir; V9 Windows çalıştırması yapılmamıştır. Güncel doğrulanmış sonuçlar yukarıdaki Linux testleridir. Testler tüm olası girdiler için hatasızlık garantisi vermez.
