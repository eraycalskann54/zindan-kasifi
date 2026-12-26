#include "hatalar.hpp"
#include "ikili_arama_agaci.hpp"
#include "oyun.hpp"
#include "seviye.hpp"
#include "skor_kaydi.hpp"

#include <cctype>
#include <cstddef>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

int menuSecimiOku() {
    int secim = -1;
    while (!(std::cin >> secim)) {
        if (std::cin.eof()) {
            return 0;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Lütfen geçerli bir sayı girin: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return secim;
}

unsigned int tohumOku() {
    std::cout << "Rastgelelik tohumu (varsayılan 42 için Enter): ";
    std::string satir;
    if (!std::getline(std::cin, satir) || satir.empty()) {
        return 42U;
    }
    try {
        const unsigned long deger = std::stoul(satir);
        return static_cast<unsigned int>(deger);
    } catch (const std::exception&) {
        std::cout << "Geçersiz tohum, varsayılan 42 kullanılıyor.\n";
        return 42U;
    }
}

void skorTablosunuYazdir(const zindan::IkiliAramaAgaci<zindan::SkorKaydi>& tablo) {
    std::cout << "\n=== Oturum Skor Tablosu (BST İç Sıra) ===\n";
    if (tablo.bosMu()) {
        std::cout << "Henüz tamamlanmış oyun kaydı yok.\n";
        return;
    }
    std::size_t sira = 1;
    for (const auto& kayit : tablo) {
        std::cout << sira++ << ". " << kayit << '\n';
    }
}

void esyaMenuIsle(zindan::Oyun& oyun) {
    const auto& canta = oyun.oyuncu().canta();
    if (canta.empty()) {
        std::cout << "Çantan boş.\n";
        return;
    }

    std::cout << "Çanta: ";
    for (std::size_t i = 0; i < canta.size(); ++i) {
        if (i > 0) {
            std::cout << "  ";
        }
        std::cout << (i + 1) << ") " << canta[i]->ad() << ' ' << canta[i]->aciklama();
    }
    std::cout << "\nHangisi? (iptal için 0): ";

    const int secim = menuSecimiOku();
    if (secim <= 0 || static_cast<std::size_t>(secim) > canta.size()) {
        std::cout << "Eşya kullanımı iptal edildi.\n";
        return;
    }

    oyun.esyaKullanVeTurIlerle(static_cast<std::size_t>(secim - 1));
}

bool oyunOturumuOyna(zindan::Oyun& oyun,
                     zindan::IkiliAramaAgaci<zindan::SkorKaydi>& skorTablosu) {
    while (oyun.durum() == zindan::OyunDurumu::DevamEdiyor) {
        oyun.ekraniYazdir(std::cout);
        std::cout << "Komut (k/g/d/b yürü, e eşya, r radar, y kaydet, q çık): ";

        std::string satir;
        if (!std::getline(std::cin, satir)) {
            return false;
        }

        char komut = '\0';
        for (char c : satir) {
            if (!std::isspace(static_cast<unsigned char>(c))) {
                komut = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                break;
            }
        }

        if (komut == '\0') {
            continue;
        }

        if (komut == 'e') {
            esyaMenuIsle(oyun);
        } else if (komut == 'r') {
            std::cout << '\n' << oyun.radarRaporu(4);
        } else if (komut == 'y') {
            std::cout << "Kayıt dosya yolu (varsayılan kayit.txt): ";
            std::string yol;
            if (!std::getline(std::cin, yol) || yol.empty()) {
                yol = "kayit.txt";
            }
            try {
                oyun.kaydet(yol);
                std::cout << "Oyun kaydedildi: " << yol << '\n';
            } catch (const std::exception& e) {
                std::cout << "Kaydetme hatası: " << e.what() << '\n';
            }
        } else if (!oyun.turOyna(komut)) {
            std::cout << "Geçersiz komut! Yönler: k (kuzey), g (güney), d (doğu), b (batı).\n";
        }
    }

    oyun.ekraniYazdir(std::cout);

    if (oyun.durum() == zindan::OyunDurumu::Kazandi) {
        std::cout << "\n>>> TEBRİKLER! Zindandan sağ çıktın! Toplam Puan: "
                  << oyun.puan() << " <<<\n";
        skorTablosu.ekle(oyun.skorKaydiOlustur());
    } else if (oyun.durum() == zindan::OyunDurumu::Kaybetti) {
        std::cout << "\n>>> OYUN BİTTİ! Zindanda yenildin. Puan: "
                  << oyun.puan() << " <<<\n";
        skorTablosu.ekle(oyun.skorKaydiOlustur());
    } else {
        std::cout << "\nAna menüye dönülüyor.\n";
        return false;
    }

    std::cout << "Aynı seviyeyi yeniden başlatmak ister misin? (e/h): ";
    std::string cevap;
    if (!std::getline(std::cin, cevap) || cevap.empty()) {
        return false;
    }
    const char ilk = static_cast<char>(std::tolower(static_cast<unsigned char>(cevap.front())));
    return ilk == 'e';
}

}

int main() {
    const std::vector<zindan::SeviyeTanimi> seviyeler = zindan::yerlesikSeviyeler();
    zindan::IkiliAramaAgaci<zindan::SkorKaydi> skorTablosu;

    std::cout << "=========================================\n";
    std::cout << "     ZİNDAN KAŞİFİ — C++20 Konsol Oyunu\n";
    std::cout << "=========================================\n";

    while (true) {
        std::cout << "\n====== Ana Menü ======\n";
        std::cout << "1) Yeni oyun (yerleşik seviye seç)\n";
        std::cout << "2) Dosyadan seviye yükle\n";
        std::cout << "3) Kayıtlı oyunu yükle\n";
        std::cout << "4) Skor tablosu (BST)\n";
        std::cout << "5) Bozuk seviye doğrulama testi\n";
        std::cout << "0) Çıkış\n";
        std::cout << "Seçiminiz: ";

        const int secim = menuSecimiOku();
        if (secim == 0) {
            std::cout << "Görüşmek üzere, kaşif!\n";
            break;
        }

        if (secim == 1) {
            std::cout << "\n--- Yerleşik Seviyeler ---\n";
            for (std::size_t i = 0; i < seviyeler.size(); ++i) {
                std::cout << (i + 1) << ") " << seviyeler[i].ad << '\n';
            }
            std::cout << "Seviye no: ";
            const int seviyeSecim = menuSecimiOku();
            if (seviyeSecim < 1 || static_cast<std::size_t>(seviyeSecim) > seviyeler.size()) {
                std::cout << "Geçersiz seviye seçimi.\n";
                continue;
            }

            const unsigned int tohum = tohumOku();
            const auto& secilen = seviyeler[static_cast<std::size_t>(seviyeSecim - 1)];

            bool yenidenBasla = true;
            while (yenidenBasla) {
                zindan::Oyun oyun(tohum);
                try {
                    oyun.seviyeYukle(secilen.satirlar, secilen.ad, tohum);
                    yenidenBasla = oyunOturumuOyna(oyun, skorTablosu);
                } catch (const zindan::GecersizSeviye& e) {
                    std::cout << "Seviye yüklenemedi -> Satır " << e.satirNo()
                              << ": " << e.neden() << '\n';
                    yenidenBasla = false;
                }
            }
        } else if (secim == 2) {
            std::cout << "Seviye dosya yolu (ör. data/seviye3.txt veya data/bozuk_seviye.txt): ";
            std::string yol;
            if (!std::getline(std::cin, yol) || yol.empty()) {
                std::cout << "Dosya yolu boş olamaz.\n";
                continue;
            }
            const unsigned int tohum = tohumOku();

            bool yenidenBasla = true;
            while (yenidenBasla) {
                zindan::Oyun oyun(tohum);
                try {
                    oyun.dosyadanSeviyeYukle(yol, tohum);
                    yenidenBasla = oyunOturumuOyna(oyun, skorTablosu);
                } catch (const zindan::GecersizSeviye& e) {
                    std::cout << "\n[HATA] " << e.what() << '\n';
                    std::cout << "Oyun çökmedi; ana menüden başka bir seviye seçebilirsiniz.\n";
                    yenidenBasla = false;
                }
            }
        } else if (secim == 3) {
            std::cout << "Kayıt dosya yolu (varsayılan kayit.txt): ";
            std::string yol;
            if (!std::getline(std::cin, yol) || yol.empty()) {
                yol = "kayit.txt";
            }
            zindan::Oyun oyun;
            try {
                oyun.yukle(yol);
                std::cout << "Kayıt başarıyla yüklendi: " << oyun.seviyeAdi() << '\n';
                oyunOturumuOyna(oyun, skorTablosu);
            } catch (const zindan::GecersizSeviye& e) {
                std::cout << "\n[HATA] Kayıt yüklenemedi: " << e.what() << '\n';
            }
        } else if (secim == 4) {
            skorTablosunuYazdir(skorTablosu);
        } else if (secim == 5) {
            const std::vector<std::string> bozukHarita = {
                "########",
                "#@....>#",
                "#.##",
                "########"
            };
            zindan::Oyun oyun;
            try {
                oyun.seviyeYukle(bozukHarita, "Bozuk Demo");
            } catch (const zindan::GecersizSeviye& e) {
                std::cout << "\nBozuk seviye yakalandı!\n"
                          << "  Hatalı satır: " << e.satirNo() << '\n'
                          << "  Neden       : " << e.neden() << '\n'
                          << "  Program kararlı biçimde çalışmaya devam ediyor.\n";
            }
        } else {
            std::cout << "Geçersiz menü seçeneği.\n";
        }
    }

    return 0;
}
