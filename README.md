# Zindan Kaşifi — Metin Tabanlı Zindan Oyunu (Proje 4)

Karadeniz Teknik Üniversitesi — Bilgisayar Bilimleri  
**Yazılım Geliştirme I (BILB2001)** · 2026–2027 Güz Yarıyılı · **C++20**

Kodda karakter dizileriyle (`#` duvar, `.` zemin, `@` oyuncu, `g/s/E` canavarlar, `!` iksir, `/` kılıç, `>` çıkış) tanımlanan bir zindanda; oyuncunun farklı davranışlara sahip canavarlarla savaşıp eşya toplayarak çıkışa ulaşmaya çalıştığı, tur tabanlı, deterministik C++20 konsol uygulaması.

---

## Öğrenci Bilgileri

| Ad Soyad | Öğrenci Numarası | Bölüm / Sınıf | GitHub |
| --- | --- | --- | --- |
| **Eray Çalışkan** | **453748** | KTÜ Bilgisayar Bilimleri — 2. Sınıf | [@eraycalskann54](https://github.com/eraycalskann54) |

* **GitHub Deposu:** https://github.com/eraycalskann54/zindan-kasifi
* **Demo Videosu:** https://drive.google.com/file/d/1R02PtMpNm6ubvinbIWX8xnbFcZggwnCN/view?usp=drivesdk

---

## Gereksinimler

- **C++20 Derleyici:** `g++ 11+`, `clang++ 14+` veya `Visual Studio 2022 (MSVC 19.30+)`
- **CMake:** `3.20+`
- **Git**

---

## Derleme, Çalıştırma ve Test Komutları

### Linux / macOS (g++ veya clang++)

```bash
cmake -S . -B build
cmake --build build
./build/uygulama
```

Testleri çalıştırmak için:

```bash
ctest --test-dir build --output-on-failure
```

AddressSanitizer + UndefinedBehaviorSanitizer doğrulaması için:

```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
./build-asan/testler
```

### Windows (PowerShell / CMD)

Türkçe karakterlerin konsolda doğru görünmesi için çalıştırmadan önce UTF-8 kod sayfasını etkinleştirin:

```powershell
chcp 65001
cmake -S . -B build
cmake --build build
```

**MSVC (Visual Studio 2022) ile çalıştırma ve test:**

```powershell
.\build\Debug\uygulama.exe
ctest --test-dir build -C Debug --output-on-failure
```

**MSYS2 / MinGW (g++ / clang++) ile çalıştırma ve test:**

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\uygulama.exe
ctest --test-dir build --output-on-failure
```

---

## Oyun İçi Komutlar ve Semboller

| Sembol | Anlamı | Komut | İşlev |
| --- | --- | --- | --- |
| `#` | Duvar | `k` | Kuzeye yürü / saldır |
| `.` | Zemin | `g` | Güneye yürü / saldır |
| `@` | Oyuncu | `d` | Doğuya yürü / saldır |
| `g` | Goblin (BFS ile kovalar, hız 7) | `b` | Batıya yürü / saldır |
| `s` | İskelet (tohumlu rastgele, hız 5) | `e` | Çantadan eşya kullan |
| `E` | Ejderha (yerinde durur, 2 kare alev, hız 3) | `r` | Radar / sorgu raporu (E5) |
| `!` | Küçük iksir (`+5` can, tek kullanımlık) | `y` | Oyunu dosyaya kaydet (E6) |
| `/` | Demir kılıç (`+2` güç, kalıcı) | `q` | Seviyeden çık |
| `>` | Zindan çıkışı (kazanma hedefi) | | |

---

## Yerleşik ve Örnek Veriler

- **Seviye 1 — Giriş Koridoru** (`12×7`): Proje yönergesindeki referans harita (`1` oyuncu, `3` canavar, `2` eşya).
- **Seviye 2 — Labirent Mahzeni** (`15×9`): Duvarların arkasından en kısa yolu bulan Akıllı Goblin (BFS) mekaniğini öne çıkaran harita.
- **Seviye 3 — Ejderha İnleri** (`16×9`): Çoklu canavar ve iki ejderhalı zorlu seviye.
- **Harici Örnek Seviyeler (`data/`):**
  - `data/seviye3.txt`: Dosyadan seviye yükleme (E6) için geçerli örnek seviye.
  - `data/bozuk_seviye.txt`: Satır uzunluğu bozuk (3. satır) örnek dosya — `GecersizSeviye` istisnasını (E4) canlı göstermek için.

---

## Tamamlanan Gereksinimler

### Zorunlu Gereksinimler (Z1–Z7)
- **Z1 (`Konum`, `Yon`):** `x, y`, `+`, `+=`, `==`, `operator<<`, `enum class Yon` ve `adim(Yon)`.
- **Z2 (`Izgara<T>`):** Tek `std::unique_ptr<T[]>` bloğunda 2B generic ızgara, `const`/non-`const` `operator[](Konum)`, `icindeMi(Konum)`, `begin()/end()`.
- **Z3 (Seviyeler):** Kodda tanımlı 3 yerleşik seviye, satır uzunluğu/karakter/`@`/`>` doğrulaması.
- **Z4 (Canavar Hiyerarşisi):** Soyut `Canavar` tabanı ve `Goblin`, `Iskelet`, `Ejderha` alt sınıfları (`dynamic_cast` olmadan tam çokbiçimlilik).
- **Z5 (Eşya Hiyerarşisi):** Soyut `Esya` tabanı, `Iksir` (tek kullanımlık) ve `Silah` (kalıcı); `std::vector<std::unique_ptr<Esya>>` çantası.
- **Z6 (Oyun Döngüsü ve Mesajlar):** `Oyun::turOyna(char)`, `std::erase_if` ile güvenli ölü temizliği, kendi `Kuyruk<std::string>` kabımızla son 5 olay mesajı.
- **Z7 (Tekrarlanabilir Rastgelelik):** `Oyun` içinde sabit tohumlu `std::mt19937`; aynı tohum ve komutlar birebir aynı oyunu üretir.

### Ek Puan Maddeleri (E1–E6, Toplam +18 / En Çok +15)
- **E1 — Akıllı Goblin (+3):** `Goblin::hamleSec`, kendi `Kuyruk<Konum>` ve `Izgara<bool>` kaplarımızla BFS yaparak duvarların arkasından en kısa yolu bulur.
- **E2 — İnisiyatif Sırası (+3):** Kendi `Obek<T>` (max-heap) şablonumuz ile canavarlar her turda `hiz` değerine göre hamle yapar.
- **E3 — Skor Tablosu (+3):** Kendi `IkiliAramaAgaci<SkorKaydi>` (BST) şablonumuz ve yığın tabanlı `const_iterator` ile oturum skorları iç sıra (in-order) sıralı gösterilir.
- **E4 — Bozuk Seviye İstisnası (+3):** `GecersizSeviye` hatalı satır numarasını ve nedenini taşır; menü çökmeden başka seviye seçtirir.
- **E5 — Generic Algoritmalar (+3):** Kendi `bul`, `filtrele`, `enKucuguBul` şablonlarımız ve lambda ifadeleriyle "en yakın canavar" ve "görüş mesafesindekiler" sorguları (`r` komutu).
- **E6 — Kaydet, Yükle ve Dosyadan Seviye (+3):** Harita, oyuncu, çanta, canavarlar, tur, mesajlar ve `std::mt19937` iç durumu metin dosyasına kaydedilip birebir geri yüklenir; yeni seviyeler `.txt` dosyalarından açılabilir.

---

## Proje Dizin Yapısı

```text
zindan-kasifi/
├── CMakeLists.txt
├── .gitignore
├── README.md
├── include/
│   ├── konum.hpp
│   ├── izgara.hpp
│   ├── kuyruk.hpp
│   ├── obek.hpp
│   ├── ikili_arama_agaci.hpp
│   ├── algoritmalar.hpp
│   ├── hatalar.hpp
│   ├── esya.hpp
│   ├── iksir.hpp
│   ├── silah.hpp
│   ├── oyuncu.hpp
│   ├── canavar.hpp
│   ├── goblin.hpp
│   ├── iskelet.hpp
│   ├── ejderha.hpp
│   ├── seviye.hpp
│   ├── skor_kaydi.hpp
│   └── oyun.hpp
├── src/
│   ├── konum.cpp
│   ├── hatalar.cpp
│   ├── esya.cpp
│   ├── iksir.cpp
│   ├── silah.cpp
│   ├── oyuncu.cpp
│   ├── canavar.cpp
│   ├── goblin.cpp
│   ├── iskelet.cpp
│   ├── ejderha.cpp
│   ├── seviye.cpp
│   ├── skor_kaydi.cpp
│   ├── oyun.cpp
│   └── main.cpp
├── tests/
│   └── testler.cpp
├── data/
│   ├── seviye3.txt
│   └── bozuk_seviye.txt
└── docs/
    ├── rapor.pdf
    ├── sinif-diyagrami.png
    ├── sinif-diyagrami.mmd
    └── sunum.pdf
```
