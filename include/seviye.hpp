#pragma once

#include <string>
#include <vector>

namespace zindan {

struct SeviyeTanimi {
    std::string ad;
    std::vector<std::string> satirlar;
};

std::vector<SeviyeTanimi> yerlesikSeviyeler();

void seviyeyiDogrula(const std::vector<std::string>& satirlar);

std::vector<std::string> dosyadanSeviyeOku(const std::string& dosyaYolu);

}
