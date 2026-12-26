#include "iskelet.hpp"

#include <array>
#include <cstddef>
#include <vector>

namespace zindan {

Iskelet::Iskelet(Konum konum)
    : Canavar("İskelet", konum, 6, 2, 5, 80) {}

Konum Iskelet::hamleSec(Konum,
                        const Izgara<char>& harita,
                        std::mt19937& motor) const {
    const std::array<Yon, 4> yonler = {
        Yon::Kuzey, Yon::Guney, Yon::Dogu, Yon::Bati
    };

    std::vector<Konum> uygunAdimlar;
    uygunAdimlar.reserve(4);
    for (Yon y : yonler) {
        const Konum hedef = konum_ + adim(y);
        if (harita.icindeMi(hedef) && harita[hedef] != '#') {
            uygunAdimlar.push_back(hedef);
        }
    }

    if (uygunAdimlar.empty()) {
        return konum_;
    }

    std::uniform_int_distribution<std::size_t> dagilim(0, uygunAdimlar.size() - 1);
    return uygunAdimlar[dagilim(motor)];
}

}
