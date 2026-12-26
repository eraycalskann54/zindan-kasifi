#pragma once

#include <ostream>
#include <string>

namespace zindan {

struct SkorKaydi {
    std::string seviyeAdi;
    int puan = 0;
    int tur = 0;
    bool kazandi = false;

    bool operator<(const SkorKaydi& diger) const noexcept;
    bool operator==(const SkorKaydi&) const = default;
};

std::ostream& operator<<(std::ostream& os, const SkorKaydi& kayit);

}
