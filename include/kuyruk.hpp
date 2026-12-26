#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

namespace zindan {

template <typename T>
class Kuyruk {
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;

        explicit Dugum(const T& d) : deger(d), sonraki(nullptr) {}
        explicit Dugum(T&& d) : deger(std::move(d)), sonraki(nullptr) {}
    };

public:
    class const_iterator {
    public:
        explicit const_iterator(const Dugum* dugum) noexcept : dugum_(dugum) {}

        const T& operator*() const { return dugum_->deger; }
        const T* operator->() const { return &(dugum_->deger); }

        const_iterator& operator++() noexcept {
            dugum_ = dugum_->sonraki.get();
            return *this;
        }

        bool operator!=(const const_iterator& diger) const noexcept {
            return dugum_ != diger.dugum_;
        }

        bool operator==(const const_iterator& diger) const noexcept {
            return dugum_ == diger.dugum_;
        }

    private:
        const Dugum* dugum_;
    };

    Kuyruk() = default;

    ~Kuyruk() {
        temizle();
    }

    Kuyruk(const Kuyruk& diger) {
        for (const T& oge : diger) {
            ekle(oge);
        }
    }

    Kuyruk& operator=(const Kuyruk& diger) {
        if (this != &diger) {
            Kuyruk kopya(diger);
            takas(kopya);
        }
        return *this;
    }

    Kuyruk(Kuyruk&& diger) noexcept
        : bas_(std::move(diger.bas_)),
          son_(diger.son_),
          boyut_(diger.boyut_) {
        diger.son_ = nullptr;
        diger.boyut_ = 0;
    }

    Kuyruk& operator=(Kuyruk&& diger) noexcept {
        if (this != &diger) {
            temizle();
            bas_ = std::move(diger.bas_);
            son_ = diger.son_;
            boyut_ = diger.boyut_;
            diger.son_ = nullptr;
            diger.boyut_ = 0;
        }
        return *this;
    }

    void ekle(const T& deger) {
        auto yeniDugum = std::make_unique<Dugum>(deger);
        Dugum* ham = yeniDugum.get();
        if (son_ == nullptr) {
            bas_ = std::move(yeniDugum);
        } else {
            son_->sonraki = std::move(yeniDugum);
        }
        son_ = ham;
        ++boyut_;
    }

    void ekle(T&& deger) {
        auto yeniDugum = std::make_unique<Dugum>(std::move(deger));
        Dugum* ham = yeniDugum.get();
        if (son_ == nullptr) {
            bas_ = std::move(yeniDugum);
        } else {
            son_->sonraki = std::move(yeniDugum);
        }
        son_ = ham;
        ++boyut_;
    }

    void cikar() {
        if (bosMu()) {
            throw std::out_of_range("Bos kuyruktan eleman cikarilamaz.");
        }
        bas_ = std::move(bas_->sonraki);
        if (bas_ == nullptr) {
            son_ = nullptr;
        }
        --boyut_;
    }

    T& on() {
        if (bosMu()) {
            throw std::out_of_range("Bos kuyrugun on elemani yok.");
        }
        return bas_->deger;
    }

    const T& on() const {
        if (bosMu()) {
            throw std::out_of_range("Bos kuyrugun on elemani yok.");
        }
        return bas_->deger;
    }

    bool bosMu() const noexcept { return boyut_ == 0; }
    std::size_t boyut() const noexcept { return boyut_; }

    void temizle() noexcept {
        while (bas_ != nullptr) {
            bas_ = std::move(bas_->sonraki);
        }
        son_ = nullptr;
        boyut_ = 0;
    }

    const_iterator begin() const noexcept { return const_iterator(bas_.get()); }
    const_iterator end() const noexcept { return const_iterator(nullptr); }

private:
    void takas(Kuyruk& diger) noexcept {
        std::swap(bas_, diger.bas_);
        std::swap(son_, diger.son_);
        std::swap(boyut_, diger.boyut_);
    }

    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr;
    std::size_t boyut_ = 0;
};

}
