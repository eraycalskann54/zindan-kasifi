#pragma once

#include "canavar.hpp"

namespace zindan {

class Iskelet : public Canavar {
public:
    explicit Iskelet(Konum konum);

    char sembol() const noexcept override { return 's'; }
    std::string turEtiketi() const override { return "ISKELET"; }

    Konum hamleSec(Konum oyuncu,
                   const Izgara<char>& harita,
                   std::mt19937& motor) const override;
};

}
