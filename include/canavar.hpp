#pragma once

#include "izgara.hpp"
#include "konum.hpp"

#include <memory>
#include <random>
#include <string>

namespace zindan {

class Canavar {
public:
    Canavar(std::string ad, Konum konum, int can, int guc, int hiz, int puanDegeri);
    virtual ~Canavar() = default;

    virtual char sembol() const noexcept = 0;
    virtual std::string turEtiketi() const = 0;
    virtual Konum hamleSec(Konum oyuncu,
                           const Izgara<char>& harita,
                           std::mt19937& motor) const = 0;

    virtual int saldiriMenzili() const noexcept { return 1; }
    virtual bool saldirabilirMi(Konum oyuncu, const Izgara<char>& harita) const;
    virtual std::string saldiriMesaji(int hasar) const;

    void hasarAl(int miktar) noexcept;
    void canAyarla(int yeniCan) noexcept;
    bool yasiyorMu() const noexcept { return can_ > 0; }

    Konum konum() const noexcept { return konum_; }
    void konumAyarla(Konum yeniKonum) noexcept { konum_ = yeniKonum; }

    const std::string& ad() const noexcept { return ad_; }
    int can() const noexcept { return can_; }
    int maksCan() const noexcept { return maksCan_; }
    int guc() const noexcept { return guc_; }
    int hiz() const noexcept { return hiz_; }
    int puanDegeri() const noexcept { return puanDegeri_; }

    static std::unique_ptr<Canavar> turdenOlustur(const std::string& etiket,
                                                  Konum konum,
                                                  int can = -1);

protected:
    std::string ad_;
    Konum konum_;
    int can_;
    int maksCan_;
    int guc_;
    int hiz_;
    int puanDegeri_;
};

}
