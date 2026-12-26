#pragma once

#include "esya.hpp"
#include "konum.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace zindan {

class Oyuncu {
public:
    Oyuncu(Konum konum = {}, int maksCan = 20, int guc = 3);

    Konum konum() const noexcept { return konum_; }
    void konumAyarla(Konum yeniKonum) noexcept { konum_ = yeniKonum; }

    int can() const noexcept { return can_; }
    int maksCan() const noexcept { return maksCan_; }
    int guc() const noexcept { return guc_; }
    bool yasiyorMu() const noexcept { return can_ > 0; }

    void hasarAl(int miktar) noexcept;
    void iyiles(int miktar) noexcept;
    void gucArtir(int miktar) noexcept;
    void durumAyarla(Konum konum, int can, int maksCan, int guc) noexcept;

    void esyaEkle(std::unique_ptr<Esya> esya);
    std::string esyaKullan(std::size_t sira);

    std::size_t cantaBoyutu() const noexcept { return canta_.size(); }
    const std::vector<std::unique_ptr<Esya>>& canta() const noexcept { return canta_; }
    void cantayiTemizle() noexcept { canta_.clear(); }

private:
    Konum konum_;
    int can_;
    int maksCan_;
    int guc_;
    std::vector<std::unique_ptr<Esya>> canta_;
};

}
