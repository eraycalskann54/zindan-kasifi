#pragma once

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

namespace zindan {

template <typename T>
class IkiliAramaAgaci {
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sol;
        std::unique_ptr<Dugum> sag;

        explicit Dugum(const T& d) : deger(d), sol(nullptr), sag(nullptr) {}
    };

public:
    class const_iterator {
    public:
        explicit const_iterator(const Dugum* kok) {
            solaIn(kok);
        }

        const T& operator*() const { return yigin_.back()->deger; }
        const T* operator->() const { return &(yigin_.back()->deger); }

        const_iterator& operator++() {
            const Dugum* mevcut = yigin_.back();
            yigin_.pop_back();
            solaIn(mevcut->sag.get());
            return *this;
        }

        bool operator!=(const const_iterator& diger) const noexcept {
            return tepeDugum() != diger.tepeDugum();
        }

        bool operator==(const const_iterator& diger) const noexcept {
            return tepeDugum() == diger.tepeDugum();
        }

    private:
        void solaIn(const Dugum* d) {
            while (d != nullptr) {
                yigin_.push_back(d);
                d = d->sol.get();
            }
        }

        const Dugum* tepeDugum() const noexcept {
            return yigin_.empty() ? nullptr : yigin_.back();
        }

        std::vector<const Dugum*> yigin_;
    };

    IkiliAramaAgaci() = default;
    ~IkiliAramaAgaci() = default;

    IkiliAramaAgaci(const IkiliAramaAgaci& diger)
        : kok_(klonla(diger.kok_.get())), boyut_(diger.boyut_) {}

    IkiliAramaAgaci& operator=(const IkiliAramaAgaci& diger) {
        if (this != &diger) {
            IkiliAramaAgaci kopya(diger);
            std::swap(kok_, kopya.kok_);
            std::swap(boyut_, kopya.boyut_);
        }
        return *this;
    }

    IkiliAramaAgaci(IkiliAramaAgaci&& diger) noexcept
        : kok_(std::move(diger.kok_)), boyut_(diger.boyut_) {
        diger.boyut_ = 0;
    }

    IkiliAramaAgaci& operator=(IkiliAramaAgaci&& diger) noexcept {
        if (this != &diger) {
            kok_ = std::move(diger.kok_);
            boyut_ = diger.boyut_;
            diger.boyut_ = 0;
        }
        return *this;
    }

    void ekle(const T& deger) {
        auto yeni = std::make_unique<Dugum>(deger);
        if (kok_ == nullptr) {
            kok_ = std::move(yeni);
            ++boyut_;
            return;
        }

        Dugum* mevcut = kok_.get();
        while (true) {
            if (deger < mevcut->deger) {
                if (mevcut->sol == nullptr) {
                    mevcut->sol = std::move(yeni);
                    break;
                }
                mevcut = mevcut->sol.get();
            } else {
                if (mevcut->sag == nullptr) {
                    mevcut->sag = std::move(yeni);
                    break;
                }
                mevcut = mevcut->sag.get();
            }
        }
        ++boyut_;
    }

    template <typename Islem>
    void icSiraGez(Islem&& islem) const {
        icSiraYardimci(kok_.get(), islem);
    }

    std::vector<T> icSiraListe() const {
        std::vector<T> sonuc;
        sonuc.reserve(boyut_);
        icSiraGez([&sonuc](const T& deger) { sonuc.push_back(deger); });
        return sonuc;
    }

    bool bosMu() const noexcept { return boyut_ == 0; }
    std::size_t boyut() const noexcept { return boyut_; }

    void temizle() noexcept {
        kok_.reset();
        boyut_ = 0;
    }

    const_iterator begin() const { return const_iterator(kok_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }

private:
    static std::unique_ptr<Dugum> klonla(const Dugum* d) {
        if (d == nullptr) {
            return nullptr;
        }
        auto yeni = std::make_unique<Dugum>(d->deger);
        yeni->sol = klonla(d->sol.get());
        yeni->sag = klonla(d->sag.get());
        return yeni;
    }

    template <typename Islem>
    static void icSiraYardimci(const Dugum* d, Islem& islem) {
        if (d == nullptr) {
            return;
        }
        icSiraYardimci(d->sol.get(), islem);
        islem(d->deger);
        icSiraYardimci(d->sag.get(), islem);
    }

    std::unique_ptr<Dugum> kok_;
    std::size_t boyut_ = 0;
};

}
