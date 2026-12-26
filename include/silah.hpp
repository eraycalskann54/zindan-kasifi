#pragma once

#include "esya.hpp"

#include <string>

namespace zindan {

class Silah : public Esya {
public:
    explicit Silah(std::string ad = "Demir kılıç", int bonusGuc = 2, bool kusanildi = false);

    int bonusGuc() const noexcept { return bonusGuc_; }
    bool kusanildiMi() const noexcept { return kusanildi_; }

    std::string aciklama() const override;
    char sembol() const noexcept override { return '/'; }
    bool tekKullanimlikMi() const noexcept override { return false; }
    std::string kullan(Oyuncu& oyuncu) override;
    std::string serilestir() const override;

private:
    int bonusGuc_;
    bool kusanildi_;
};

}
