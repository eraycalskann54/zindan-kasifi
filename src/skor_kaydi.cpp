#include "skor_kaydi.hpp"

namespace zindan {

bool SkorKaydi::operator<(const SkorKaydi& diger) const noexcept {
    if (puan != diger.puan) {
        return puan > diger.puan;
    }
    if (kazandi != diger.kazandi) {
        return kazandi && !diger.kazandi;
    }
    if (tur != diger.tur) {
        return tur < diger.tur;
    }
    return seviyeAdi < diger.seviyeAdi;
}

std::ostream& operator<<(std::ostream& os, const SkorKaydi& kayit) {
    os << kayit.puan << " puan | "
       << (kayit.kazandi ? "KAZANDI" : "KAYBETTİ") << " | "
       << kayit.tur << " tur | "
       << kayit.seviyeAdi;
    return os;
}

}
