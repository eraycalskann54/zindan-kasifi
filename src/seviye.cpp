#include "seviye.hpp"

#include "hatalar.hpp"

#include <cstddef>
#include <fstream>
#include <string>
#include <vector>

namespace zindan {

namespace {

bool gecerliHaritaKarakteriMi(char c) noexcept {
    switch (c) {
        case '#':
        case '.':
        case '@':
        case 'g':
        case 's':
        case 'E':
        case '!':
        case '/':
        case '>':
            return true;
        default:
            return false;
    }
}

}

std::vector<SeviyeTanimi> yerlesikSeviyeler() {
    return {
        {
            "Seviye 1 - Giriş Koridoru",
            {
                "############",
                "#@...#....>#",
                "#.##.#.##..#",
                "#..!...g#..#",
                "#.####.##.s#",
                "#....../.E.#",
                "############",
            }
        },
        {
            "Seviye 2 - Labirent Mahzeni",
            {
                "###############",
                "#@..#.....#..>#",
                "#.#.#.###.#.#.#",
                "#.#....!....#.#",
                "#.#####.###.#.#",
                "#....g..../.#.#",
                "#.###.#####.#.#",
                "#..!..s...E...#",
                "###############",
            }
        },
        {
            "Seviye 3 - Ejderha İnleri",
            {
                "################",
                "#@...#....g#..>#",
                "#.##.#.###.#.#.#",
                "#.!..#..s..#.#.#",
                "#.####.###.#.#.#",
                "#..../...#...E.#",
                "#.##.###.#####.#",
                "#..g..!...s..E.#",
                "################",
            }
        }
    };
}

void seviyeyiDogrula(const std::vector<std::string>& satirlar) {
    if (satirlar.empty()) {
        throw GecersizSeviye(0, "Seviye bos olamaz.");
    }

    const std::size_t beklenenGenislik = satirlar.front().size();
    if (beklenenGenislik == 0) {
        throw GecersizSeviye(1, "Ilk satir bos olamaz.");
    }

    int oyuncuSayisi = 0;
    int cikisSayisi = 0;

    for (std::size_t i = 0; i < satirlar.size(); ++i) {
        const int satirNo = static_cast<int>(i) + 1;
        const std::string& satir = satirlar[i];

        if (satir.size() != beklenenGenislik) {
            throw GecersizSeviye(
                satirNo,
                "Satir uzunlugu uyusmuyor (beklenen " + std::to_string(beklenenGenislik) +
                ", bulunan " + std::to_string(satir.size()) + ").");
        }

        for (char c : satir) {
            if (!gecerliHaritaKarakteriMi(c)) {
                throw GecersizSeviye(
                    satirNo,
                    std::string("Gecersiz harita karakteri: '") + c + "'.");
            }
            if (c == '@') {
                ++oyuncuSayisi;
                if (oyuncuSayisi > 1) {
                    throw GecersizSeviye(satirNo, "Birden fazla oyuncu (@) tanimlanamaz.");
                }
            } else if (c == '>') {
                ++cikisSayisi;
            }
        }
    }

    if (oyuncuSayisi == 0) {
        throw GecersizSeviye(0, "Seviyede oyuncu baslangic noktasi (@) yok.");
    }
    if (cikisSayisi == 0) {
        throw GecersizSeviye(0, "Seviyede cikis noktasi (>) yok.");
    }
}

std::vector<std::string> dosyadanSeviyeOku(const std::string& dosyaYolu) {
    std::ifstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        throw GecersizSeviye(0, "Seviye dosyasi acilamadi: " + dosyaYolu);
    }

    std::vector<std::string> satirlar;
    std::string satir;
    while (std::getline(dosya, satir)) {
        if (!satir.empty() && satir.back() == '\r') {
            satir.pop_back();
        }
        satirlar.push_back(std::move(satir));
    }

    seviyeyiDogrula(satirlar);
    return satirlar;
}

}
