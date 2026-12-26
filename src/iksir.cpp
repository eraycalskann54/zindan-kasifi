#include "iksir.hpp"

#include "oyuncu.hpp"

#include <utility>

namespace zindan {

Iksir::Iksir(std::string ad, int iyilestirme)
    : Esya(std::move(ad)), iyilestirme_(iyilestirme) {}

std::string Iksir::aciklama() const {
    return "(+" + std::to_string(iyilestirme_) + " can)";
}

std::string Iksir::kullan(Oyuncu& oyuncu) {
    oyuncu.iyiles(iyilestirme_);
    return ad_ + " içtin. Can " + std::to_string(oyuncu.can()) + "/" +
           std::to_string(oyuncu.maksCan()) + ".";
}

std::string Iksir::serilestir() const {
    return "IKSIR|" + ad_ + "|" + std::to_string(iyilestirme_);
}

}
