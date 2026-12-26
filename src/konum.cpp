#include "konum.hpp"

#include <cstdlib>

namespace zindan {

Konum adim(Yon yon) noexcept {
    switch (yon) {
        case Yon::Kuzey: return {0, -1};
        case Yon::Guney: return {0, 1};
        case Yon::Dogu:  return {1, 0};
        case Yon::Bati:  return {-1, 0};
    }
    return {};
}

int manhattanUzaklik(Konum a, Konum b) noexcept {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

std::ostream& operator<<(std::ostream& os, const Konum& k) {
    return os << '(' << k.x << ", " << k.y << ')';
}

}
