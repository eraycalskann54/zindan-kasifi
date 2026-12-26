#pragma once

#include <concepts>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

namespace zindan {

namespace detay {

template <typename T>
struct UniquePtrVektoruMu : std::false_type {};

template <typename T>
struct UniquePtrVektoruMu<std::vector<std::unique_ptr<T>>> : std::true_type {};

}

template <typename Kap, typename Kosul>
    requires (!detay::UniquePtrVektoruMu<std::remove_cvref_t<Kap>>::value)
auto bul(const Kap& kap, Kosul kosul)
    -> const std::remove_reference_t<decltype(*kap.begin())>* {
    for (const auto& oge : kap) {
        if (kosul(oge)) {
            return &oge;
        }
    }
    return nullptr;
}

template <typename T, typename Kosul>
const T* bul(const std::vector<std::unique_ptr<T>>& kap, Kosul kosul) {
    for (const auto& oge : kap) {
        if (oge != nullptr && kosul(*oge)) {
            return oge.get();
        }
    }
    return nullptr;
}

template <typename Kap, typename Kosul>
    requires (!detay::UniquePtrVektoruMu<std::remove_cvref_t<Kap>>::value) &&
             std::copy_constructible<std::decay_t<decltype(*std::declval<const Kap&>().begin())>>
auto filtrele(const Kap& kap, Kosul kosul)
    -> std::vector<std::decay_t<decltype(*kap.begin())>> {
    using OgeTipi = std::decay_t<decltype(*kap.begin())>;
    std::vector<OgeTipi> sonuc;
    for (const auto& oge : kap) {
        if (kosul(oge)) {
            sonuc.push_back(oge);
        }
    }
    return sonuc;
}

template <typename T, typename Kosul>
std::vector<const T*> filtrele(const std::vector<std::unique_ptr<T>>& kap, Kosul kosul) {
    std::vector<const T*> sonuc;
    for (const auto& oge : kap) {
        if (oge != nullptr && kosul(*oge)) {
            sonuc.push_back(oge.get());
        }
    }
    return sonuc;
}

template <typename Kap, typename Olcut, typename Kosul>
    requires (!detay::UniquePtrVektoruMu<std::remove_cvref_t<Kap>>::value)
auto enKucuguBul(const Kap& kap, Olcut olcut, Kosul kosul)
    -> const std::remove_reference_t<decltype(*kap.begin())>* {
    using OgeTipi = std::remove_reference_t<decltype(*kap.begin())>;
    const OgeTipi* enIyi = nullptr;
    for (const auto& oge : kap) {
        if (!kosul(oge)) {
            continue;
        }
        if (enIyi == nullptr || olcut(oge) < olcut(*enIyi)) {
            enIyi = &oge;
        }
    }
    return enIyi;
}

template <typename T, typename Olcut, typename Kosul>
const T* enKucuguBul(const std::vector<std::unique_ptr<T>>& kap, Olcut olcut, Kosul kosul) {
    const T* enIyi = nullptr;
    for (const auto& oge : kap) {
        if (oge == nullptr || !kosul(*oge)) {
            continue;
        }
        if (enIyi == nullptr || olcut(*oge) < olcut(*enIyi)) {
            enIyi = oge.get();
        }
    }
    return enIyi;
}

}
