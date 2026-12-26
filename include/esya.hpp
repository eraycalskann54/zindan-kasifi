#pragma once

#include <memory>
#include <string>

namespace zindan {

class Oyuncu;

class Esya {
public:
    explicit Esya(std::string ad);
    virtual ~Esya() = default;

    const std::string& ad() const noexcept { return ad_; }

    virtual std::string aciklama() const = 0;
    virtual char sembol() const noexcept = 0;
    virtual bool tekKullanimlikMi() const noexcept = 0;
    virtual std::string kullan(Oyuncu& oyuncu) = 0;
    virtual std::string serilestir() const = 0;

    static std::unique_ptr<Esya> coz(const std::string& satir);

protected:
    std::string ad_;
};

}
