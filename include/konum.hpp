#pragma once

#include <ostream>

namespace zindan {

struct Konum {
    int x = 0;
    int y = 0;

    constexpr Konum operator+(const Konum& diger) const noexcept {
        return {x + diger.x, y + diger.y};
    }

    constexpr Konum& operator+=(const Konum& diger) noexcept {
        x += diger.x;
        y += diger.y;
        return *this;
    }

    constexpr bool operator==(const Konum&) const noexcept = default;
};

enum class Yon {
    Kuzey,
    Guney,
    Dogu,
    Bati
};

Konum adim(Yon yon) noexcept;
int manhattanUzaklik(Konum a, Konum b) noexcept;
std::ostream& operator<<(std::ostream& os, const Konum& k);

}
