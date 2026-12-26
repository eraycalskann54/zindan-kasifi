#include "ejderha.hpp"

namespace zindan {

Ejderha::Ejderha(Konum konum)
    : Canavar("Ejderha", konum, 14, 4, 3, 250) {}

Konum Ejderha::hamleSec(Konum,
                        const Izgara<char>&,
                        std::mt19937&) const {
    return konum_;
}

bool Ejderha::saldirabilirMi(Konum oyuncu, const Izgara<char>& harita) const {
    const int mesafe = manhattanUzaklik(konum_, oyuncu);
    if (mesafe == 0 || mesafe > 2) {
        return false;
    }
    if (mesafe == 1) {
        return true;
    }

    if (oyuncu.y == konum_.y) {
        const Konum orta{(konum_.x + oyuncu.x) / 2, konum_.y};
        return harita.icindeMi(orta) && harita[orta] != '#';
    }
    if (oyuncu.x == konum_.x) {
        const Konum orta{konum_.x, (konum_.y + oyuncu.y) / 2};
        return harita.icindeMi(orta) && harita[orta] != '#';
    }

    const Konum kose1{oyuncu.x, konum_.y};
    const Konum kose2{konum_.x, oyuncu.y};
    const bool acik1 = harita.icindeMi(kose1) && harita[kose1] != '#';
    const bool acik2 = harita.icindeMi(kose2) && harita[kose2] != '#';
    return acik1 || acik2;
}

std::string Ejderha::saldiriMesaji(int hasar) const {
    return ad_ + " alev püskürttü ve sana " + std::to_string(hasar) + " hasar verdi.";
}

}
