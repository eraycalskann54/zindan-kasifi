#pragma once

#include "canavar.hpp"
#include "esya.hpp"
#include "izgara.hpp"
#include "konum.hpp"
#include "kuyruk.hpp"
#include "oyuncu.hpp"
#include "skor_kaydi.hpp"

#include <cstddef>
#include <memory>
#include <ostream>
#include <random>
#include <string>
#include <vector>

namespace zindan {

enum class OyunDurumu {
    DevamEdiyor,
    Kazandi,
    Kaybetti,
    CikisYapildi
};

struct YerEsyasi {
    Konum konum;
    std::unique_ptr<Esya> esya;
};

class Oyun {
public:
    static constexpr std::size_t MAKS_MESAJ = 5;

    explicit Oyun(unsigned int tohum = 42);

    void seviyeYukle(const std::vector<std::string>& satirlar,
                     std::string seviyeAdi = "Seviye",
                     unsigned int tohum = 42);

    void dosyadanSeviyeYukle(const std::string& dosyaYolu, unsigned int tohum = 42);

    bool turOyna(char komut);
    bool esyaKullanVeTurIlerle(std::size_t cantaSirasi);

    const Canavar* enYakinCanavar() const;
    std::vector<const Canavar*> gorusMesafesindekiler(int menzil) const;
    std::string radarRaporu(int gorusMesafesi = 4) const;

    void kaydet(const std::string& dosyaYolu) const;
    void yukle(const std::string& dosyaYolu);

    void ekraniYazdir(std::ostream& os) const;
    SkorKaydi skorKaydiOlustur() const;

    OyunDurumu durum() const noexcept { return durum_; }
    int tur() const noexcept { return tur_; }
    int puan() const noexcept { return puan_; }
    unsigned int tohum() const noexcept { return tohum_; }
    const std::string& seviyeAdi() const noexcept { return seviyeAdi_; }
    const Izgara<char>& harita() const noexcept { return harita_; }
    const Oyuncu& oyuncu() const noexcept { return oyuncu_; }
    const std::vector<std::unique_ptr<Canavar>>& canavarlar() const noexcept { return canavarlar_; }
    const std::vector<YerEsyasi>& yerEsyalari() const noexcept { return yerEsyalari_; }
    const Kuyruk<std::string>& mesajlar() const noexcept { return mesajlar_; }

private:
    void mesajEkle(std::string ileti);
    Canavar* konumdaCanavarBul(Konum k);
    bool konumdaBaskaCanavarVarMi(Konum k, std::size_t haricIndeks) const;
    void yerdekiEsyayiAl(Konum k);
    void canavarTurlariniOynat();
    void oluCanavarlariTemizle();

    std::string seviyeAdi_;
    Izgara<char> harita_;
    Oyuncu oyuncu_;
    std::vector<std::unique_ptr<Canavar>> canavarlar_;
    std::vector<YerEsyasi> yerEsyalari_;
    Kuyruk<std::string> mesajlar_;
    std::mt19937 motor_;
    unsigned int tohum_ = 42;
    int tur_ = 0;
    int puan_ = 0;
    OyunDurumu durum_ = OyunDurumu::DevamEdiyor;
};

}
