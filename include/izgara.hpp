#pragma once

#include "konum.hpp"

#include <cstddef>
#include <memory>
#include <stdexcept>

namespace zindan {

template <typename T>
class Izgara {
public:
    Izgara() = default;

    Izgara(int genislik, int yukseklik, const T& dolgu)
        : genislik_(genislik),
          yukseklik_(yukseklik),
          hucreler_(boyutDogrulaVeAyir(genislik, yukseklik)) {
        for (T& h : *this) {
            h = dolgu;
        }
    }

    int genislik() const noexcept { return genislik_; }
    int yukseklik() const noexcept { return yukseklik_; }

    std::size_t hucreSayisi() const noexcept {
        return static_cast<std::size_t>(genislik_) * static_cast<std::size_t>(yukseklik_);
    }

    bool bosMu() const noexcept { return hucreSayisi() == 0; }

    bool icindeMi(Konum k) const noexcept {
        return k.x >= 0 && k.y >= 0 && k.x < genislik_ && k.y < yukseklik_;
    }

    T& operator[](Konum k) {
        return hucreler_[indis(k)];
    }

    const T& operator[](Konum k) const {
        return hucreler_[indis(k)];
    }

    T* begin() noexcept { return hucreler_.get(); }
    T* end() noexcept { return hucreler_.get() + hucreSayisi(); }
    const T* begin() const noexcept { return hucreler_.get(); }
    const T* end() const noexcept { return hucreler_.get() + hucreSayisi(); }

private:
    static std::unique_ptr<T[]> boyutDogrulaVeAyir(int genislik, int yukseklik) {
        if (genislik < 0 || yukseklik < 0) {
            throw std::invalid_argument("Izgara boyutlari negatif olamaz.");
        }
        const std::size_t toplam =
            static_cast<std::size_t>(genislik) * static_cast<std::size_t>(yukseklik);
        if (toplam == 0) {
            return nullptr;
        }
        return std::make_unique<T[]>(toplam);
    }

    std::size_t indis(Konum k) const noexcept {
        return static_cast<std::size_t>(k.y) * static_cast<std::size_t>(genislik_) +
               static_cast<std::size_t>(k.x);
    }

    int genislik_ = 0;
    int yukseklik_ = 0;
    std::unique_ptr<T[]> hucreler_;
};

}
