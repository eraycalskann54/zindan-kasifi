#include "hatalar.hpp"

#include <utility>

namespace zindan {

GecersizSeviye::GecersizSeviye(int satirNo, std::string neden)
    : std::runtime_error(iletiOlustur(satirNo, neden)),
      satirNo_(satirNo),
      neden_(std::move(neden)) {}

std::string GecersizSeviye::iletiOlustur(int satirNo, const std::string& neden) {
    if (satirNo > 0) {
        return "Gecersiz seviye (satir " + std::to_string(satirNo) + "): " + neden;
    }
    return "Gecersiz seviye: " + neden;
}

}
