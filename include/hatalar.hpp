#pragma once

#include <stdexcept>
#include <string>

namespace zindan {

class GecersizSeviye : public std::runtime_error {
public:
    GecersizSeviye(int satirNo, std::string neden);

    int satirNo() const noexcept { return satirNo_; }
    const std::string& neden() const noexcept { return neden_; }

private:
    static std::string iletiOlustur(int satirNo, const std::string& neden);

    int satirNo_;
    std::string neden_;
};

}
