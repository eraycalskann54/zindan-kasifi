#include "oyuncu.hpp"

#include <algorithm>
#include <cstddef>
#include <utility>

namespace zindan {

Oyuncu::Oyuncu(Konum konum, int maksCan, int guc)
    : konum_(konum),
      can_(maksCan > 0 ? maksCan : 1),
      maksCan_(maksCan > 0 ? maksCan : 1),
      guc_(guc > 0 ? guc : 1) {}

void Oyuncu::hasarAl(int miktar) noexcept {
    if (miktar <= 0) {
        return;
    }
    can_ = can_ > miktar ? can_ - miktar : 0;
}

void Oyuncu::iyiles(int miktar) noexcept {
    if (miktar <= 0 || !yasiyorMu()) {
        return;
    }
    can_ = std::min(maksCan_, can_ + miktar);
}

void Oyuncu::gucArtir(int miktar) noexcept {
    if (miktar <= 0) {
        return;
    }
    guc_ += miktar;
}

void Oyuncu::durumAyarla(Konum konum, int can, int maksCan, int guc) noexcept {
    konum_ = konum;
    maksCan_ = maksCan > 0 ? maksCan : 1;
    can_ = std::clamp(can, 0, maksCan_);
    guc_ = guc > 0 ? guc : 1;
}

void Oyuncu::esyaEkle(std::unique_ptr<Esya> esya) {
    if (esya != nullptr) {
        canta_.push_back(std::move(esya));
    }
}

std::string Oyuncu::esyaKullan(std::size_t sira) {
    if (sira >= canta_.size()) {
        return "";
    }
    std::string mesaj = canta_[sira]->kullan(*this);
    if (canta_[sira]->tekKullanimlikMi()) {
        const auto fark = static_cast<std::ptrdiff_t>(sira);
        canta_.erase(canta_.begin() + fark);
    }
    return mesaj;
}

}
