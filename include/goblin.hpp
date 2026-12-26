#pragma once

#include "canavar.hpp"

namespace zindan {

class Goblin : public Canavar {
public:
    explicit Goblin(Konum konum);

    char sembol() const noexcept override { return 'g'; }
    std::string turEtiketi() const override { return "GOBLIN"; }

    Konum hamleSec(Konum oyuncu,
                   const Izgara<char>& harita,
                   std::mt19937& motor) const override;
};

}
