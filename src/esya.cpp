#include "esya.hpp"

#include "hatalar.hpp"
#include "iksir.hpp"
#include "silah.hpp"

#include <sstream>
#include <utility>

namespace zindan {

Esya::Esya(std::string ad) : ad_(std::move(ad)) {}

std::unique_ptr<Esya> Esya::coz(const std::string& satir) {
    std::istringstream akim(satir);
    std::string tur;
    std::string ad;

    if (!std::getline(akim, tur, '|') || !std::getline(akim, ad, '|')) {
        throw GecersizSeviye(0, "Esya kaydi bozuk: " + satir);
    }

    if (tur == "IKSIR") {
        std::string degerMetni;
        if (!std::getline(akim, degerMetni, '|')) {
            throw GecersizSeviye(0, "Iksir iyilestirme degeri eksik.");
        }
        const int iyilestirme = std::stoi(degerMetni);
        return std::make_unique<Iksir>(std::move(ad), iyilestirme);
    }

    if (tur == "SILAH") {
        std::string gucMetni;
        std::string kusanildiMetni;
        if (!std::getline(akim, gucMetni, '|') || !std::getline(akim, kusanildiMetni, '|')) {
            throw GecersizSeviye(0, "Silah kaydi eksik.");
        }
        const int bonusGuc = std::stoi(gucMetni);
        const bool kusanildi = (kusanildiMetni == "1");
        return std::make_unique<Silah>(std::move(ad), bonusGuc, kusanildi);
    }

    throw GecersizSeviye(0, "Bilinmeyen esya turu: " + tur);
}

}
