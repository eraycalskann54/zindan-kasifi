#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace zindan {

template <typename T>
class Obek {
public:
    void ekle(const T& deger) {
        veri_.push_back(deger);
        yukariTasi(veri_.size() - 1);
    }

    void ekle(T&& deger) {
        veri_.push_back(std::move(deger));
        yukariTasi(veri_.size() - 1);
    }

    void cikar() {
        if (bosMu()) {
            throw std::out_of_range("Bos obekten eleman cikarilamaz.");
        }
        veri_[0] = std::move(veri_.back());
        veri_.pop_back();
        if (!veri_.empty()) {
            asagiTasi(0);
        }
    }

    const T& tepe() const {
        if (bosMu()) {
            throw std::out_of_range("Bos obegin tepe elemani yok.");
        }
        return veri_.front();
    }

    bool bosMu() const noexcept { return veri_.empty(); }
    std::size_t boyut() const noexcept { return veri_.size(); }
    void temizle() noexcept { veri_.clear(); }

    typename std::vector<T>::const_iterator begin() const noexcept { return veri_.cbegin(); }
    typename std::vector<T>::const_iterator end() const noexcept { return veri_.cend(); }

private:
    void yukariTasi(std::size_t indis) {
        while (indis > 0) {
            const std::size_t ebeveyn = (indis - 1) / 2;
            if (veri_[ebeveyn] < veri_[indis]) {
                std::swap(veri_[ebeveyn], veri_[indis]);
                indis = ebeveyn;
            } else {
                break;
            }
        }
    }

    void asagiTasi(std::size_t indis) {
        const std::size_t n = veri_.size();
        while (true) {
            const std::size_t sol = 2 * indis + 1;
            const std::size_t sag = 2 * indis + 2;
            std::size_t enBuyuk = indis;

            if (sol < n && veri_[enBuyuk] < veri_[sol]) {
                enBuyuk = sol;
            }
            if (sag < n && veri_[enBuyuk] < veri_[sag]) {
                enBuyuk = sag;
            }
            if (enBuyuk == indis) {
                break;
            }
            std::swap(veri_[indis], veri_[enBuyuk]);
            indis = enBuyuk;
        }
    }

    std::vector<T> veri_;
};

}
