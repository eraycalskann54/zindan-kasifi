#include "canavar.hpp"

#include "ejderha.hpp"
#include "goblin.hpp"
#include "hatalar.hpp"
#include "iskelet.hpp"

#include <algorithm>
#include <utility>

namespace zindan {

Canavar::Canavar(std::string ad, Konum konum, int can, int guc, int hiz, int puanDegeri)
    : ad_(std::move(ad)),
      konum_(konum),
      can_(can > 0 ? can : 1),
      maksCan_(can > 0 ? can : 1),
      guc_(guc > 0 ? guc : 1),
      hiz_(hiz > 0 ? hiz : 1),
      puanDegeri_(puanDegeri >= 0 ? puanDegeri : 0) {}

bool Canavar::saldirabilirMi(Konum oyuncu, const Izgara<char>&) const {
    return manhattanUzaklik(konum_, oyuncu) == 1;
}

std::string Canavar::saldiriMesaji(int hasar) const {
    return ad_ + " sana " + std::to_string(hasar) + " hasar verdi.";
}

void Canavar::hasarAl(int miktar) noexcept {
    if (miktar <= 0) {
        return;
    }
    can_ = can_ > miktar ? can_ - miktar : 0;
}

void Canavar::canAyarla(int yeniCan) noexcept {
    can_ = std::clamp(yeniCan, 0, maksCan_);
}

std::unique_ptr<Canavar> Canavar::turdenOlustur(const std::string& etiket,
                                                Konum konum,
                                                int can) {
    std::unique_ptr<Canavar> canavar;
    if (etiket == "GOBLIN") {
        canavar = std::make_unique<Goblin>(konum);
    } else if (etiket == "ISKELET") {
        canavar = std::make_unique<Iskelet>(konum);
    } else if (etiket == "EJDERHA") {
        canavar = std::make_unique<Ejderha>(konum);
    } else {
        throw GecersizSeviye(0, "Bilinmeyen canavar turu: " + etiket);
    }

    if (can >= 0) {
        canavar->canAyarla(can);
    }
    return canavar;
}

}
