#pragma once

#include "esya.hpp"

#include <string>

namespace zindan {

class Iksir : public Esya {
public:
    explicit Iksir(std::string ad = "Küçük iksir", int iyilestirme = 5);

    int iyilestirme() const noexcept { return iyilestirme_; }

    std::string aciklama() const override;
    char sembol() const noexcept override { return '!'; }
    bool tekKullanimlikMi() const noexcept override { return true; }
    std::string kullan(Oyuncu& oyuncu) override;
    std::string serilestir() const override;

private:
    int iyilestirme_;
};

}
