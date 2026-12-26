#pragma once

#include "canavar.hpp"

namespace zindan {

class Ejderha : public Canavar {
public:
    explicit Ejderha(Konum konum);

    char sembol() const noexcept override { return 'E'; }
    std::string turEtiketi() const override { return "EJDERHA"; }

    Konum hamleSec(Konum oyuncu,
                   const Izgara<char>& harita,
                   std::mt19937& motor) const override;

    int saldiriMenzili() const noexcept override { return 2; }
    bool saldirabilirMi(Konum oyuncu, const Izgara<char>& harita) const override;
    std::string saldiriMesaji(int hasar) const override;
};

}
