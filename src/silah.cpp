#include "silah.hpp"

#include "oyuncu.hpp"

#include <utility>

namespace zindan {

Silah::Silah(std::string ad, int bonusGuc, bool kusanildi)
    : Esya(std::move(ad)), bonusGuc_(bonusGuc), kusanildi_(kusanildi) {}

std::string Silah::aciklama() const {
    if (kusanildi_) {
        return "(+" + std::to_string(bonusGuc_) + " güç, kuşanıldı)";
    }
    return "(+" + std::to_string(bonusGuc_) + " güç)";
}

std::string Silah::kullan(Oyuncu& oyuncu) {
    if (kusanildi_) {
        return ad_ + " zaten kuşanılı.";
    }
    kusanildi_ = true;
    oyuncu.gucArtir(bonusGuc_);
    return ad_ + " kuşandın. Güç " + std::to_string(oyuncu.guc()) + ".";
}

std::string Silah::serilestir() const {
    return "SILAH|" + ad_ + "|" + std::to_string(bonusGuc_) + "|" + (kusanildi_ ? "1" : "0");
}

}
