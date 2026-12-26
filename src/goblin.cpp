#include "goblin.hpp"

#include "kuyruk.hpp"

#include <array>

namespace zindan {

Goblin::Goblin(Konum konum)
    : Canavar("Goblin", konum, 8, 2, 7, 100) {}

Konum Goblin::hamleSec(Konum oyuncu,
                       const Izgara<char>& harita,
                       std::mt19937&) const {
    if (!harita.icindeMi(konum_) || !harita.icindeMi(oyuncu) || konum_ == oyuncu) {
        return konum_;
    }

    constexpr Konum YOK{-1, -1};
    Izgara<bool> ziyaret(harita.genislik(), harita.yukseklik(), false);
    Izgara<Konum> ebeveyn(harita.genislik(), harita.yukseklik(), YOK);

    Kuyruk<Konum> kuyruk;
    ziyaret[konum_] = true;
    kuyruk.ekle(konum_);

    const std::array<Yon, 4> yonler = {
        Yon::Dogu, Yon::Bati, Yon::Guney, Yon::Kuzey
    };

    bool bulundu = false;
    while (!kuyruk.bosMu()) {
        const Konum mevcut = kuyruk.on();
        kuyruk.cikar();

        if (mevcut == oyuncu) {
            bulundu = true;
            break;
        }

        for (Yon y : yonler) {
            const Konum komsu = mevcut + adim(y);
            if (!harita.icindeMi(komsu) || ziyaret[komsu] || harita[komsu] == '#') {
                continue;
            }
            ziyaret[komsu] = true;
            ebeveyn[komsu] = mevcut;
            kuyruk.ekle(komsu);
        }
    }

    if (!bulundu) {
        return konum_;
    }

    Konum ilkAdim = oyuncu;
    while (ebeveyn[ilkAdim] != konum_ && ebeveyn[ilkAdim] != YOK) {
        ilkAdim = ebeveyn[ilkAdim];
    }
    return ilkAdim;
}

}
