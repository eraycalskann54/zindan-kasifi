#include "algoritmalar.hpp"
#include "ejderha.hpp"
#include "goblin.hpp"
#include "hatalar.hpp"
#include "ikili_arama_agaci.hpp"
#include "iksir.hpp"
#include "iskelet.hpp"
#include "izgara.hpp"
#include "konum.hpp"
#include "kuyruk.hpp"
#include "obek.hpp"
#include "oyun.hpp"
#include "oyuncu.hpp"
#include "seviye.hpp"
#include "silah.hpp"
#include "skor_kaydi.hpp"

#include <cassert>
#include <cstdio>
#include <iostream>
#include <memory>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

using namespace zindan;

void testKonumVeYon() {
    Konum a{3, 4};
    assert(a + adim(Yon::Kuzey) == (Konum{3, 3}));
    assert(a + adim(Yon::Guney) == (Konum{3, 5}));
    assert(a + adim(Yon::Dogu) == (Konum{4, 4}));
    assert(a + adim(Yon::Bati) == (Konum{2, 4}));

    a += Konum{2, -1};
    assert(a == (Konum{5, 3}));
    assert(a != (Konum{5, 4}));
    assert(manhattanUzaklik(Konum{1, 1}, Konum{4, 5}) == 7);

    std::ostringstream os;
    os << a;
    assert(os.str() == "(5, 3)");
}

void testIzgara() {
    Izgara<int> bos;
    assert(bos.bosMu());
    assert(bos.hucreSayisi() == 0);
    assert(bos.begin() == bos.end());
    assert(!bos.icindeMi(Konum{0, 0}));

    bool hataYakalandi = false;
    try {
        Izgara<char> hatali(-2, 3, '.');
        (void)hatali;
    } catch (const std::invalid_argument&) {
        hataYakalandi = true;
    }
    assert(hataYakalandi);

    Izgara<char> harita(5, 3, '.');
    assert(harita.genislik() == 5);
    assert(harita.yukseklik() == 3);
    assert(harita.icindeMi(Konum{0, 0}));
    assert(harita.icindeMi(Konum{4, 2}));
    assert(!harita.icindeMi(Konum{-1, 0}));
    assert(!harita.icindeMi(Konum{5, 0}));
    assert(!harita.icindeMi(Konum{0, 3}));

    harita[Konum{4, 2}] = '#';
    const Izgara<char>& sabitHarita = harita;
    assert(sabitHarita[(Konum{4, 2})] == '#');
    assert(sabitHarita[(Konum{0, 0})] == '.');

    int sayac = 0;
    for (char c : sabitHarita) {
        (void)c;
        ++sayac;
    }
    assert(sayac == 15);
}

void testKuyruk() {
    Kuyruk<int> k;
    assert(k.bosMu());
    assert(k.boyut() == 0);
    assert(k.begin() == k.end());

    bool cikarHatasi = false;
    try {
        k.cikar();
    } catch (const std::out_of_range&) {
        cikarHatasi = true;
    }
    assert(cikarHatasi);

    k.ekle(10);
    assert(k.boyut() == 1);
    assert(k.on() == 10);
    k.cikar();
    assert(k.bosMu());

    k.ekle(1);
    k.ekle(2);
    k.ekle(3);
    std::vector<int> gezilen;
    for (const auto& x : k) {
        gezilen.push_back(x);
    }
    assert((gezilen == std::vector<int>{1, 2, 3}));

    Kuyruk<int> kopya = k;
    kopya.cikar();
    kopya.ekle(99);
    assert(k.on() == 1);
    assert(k.boyut() == 3);
    assert(kopya.on() == 2);

    Kuyruk<int> tasinan = std::move(k);
    assert(k.bosMu());
    assert(tasinan.boyut() == 3);
    k.ekle(42);
    assert(k.boyut() == 1 && k.on() == 42);
}

void testObek() {
    Obek<int> obek;
    assert(obek.bosMu());

    bool tepeHatasi = false;
    try {
        (void)obek.tepe();
    } catch (const std::out_of_range&) {
        tepeHatasi = true;
    }
    assert(tepeHatasi);

    const std::vector<int> girdiler = {3, 10, 1, 7, 10, 5, 2};
    for (int x : girdiler) {
        obek.ekle(x);
    }
    assert(obek.boyut() == girdiler.size());

    std::vector<int> cikanlar;
    while (!obek.bosMu()) {
        cikanlar.push_back(obek.tepe());
        obek.cikar();
    }
    assert((cikanlar == std::vector<int>{10, 10, 7, 5, 3, 2, 1}));
}

void testIkiliAramaAgaci() {
    IkiliAramaAgaci<SkorKaydi> agac;
    assert(agac.bosMu());
    assert(agac.begin() == agac.end());

    agac.ekle(SkorKaydi{"Seviye 1", 300, 12, false});
    agac.ekle(SkorKaydi{"Seviye 2", 850, 18, true});
    agac.ekle(SkorKaydi{"Seviye 1", 620, 10, true});
    agac.ekle(SkorKaydi{"Seviye 3", 850, 15, true});

    assert(agac.boyut() == 4);

    std::vector<int> puanlar;
    for (const auto& kayit : agac) {
        puanlar.push_back(kayit.puan);
    }
    assert((puanlar == std::vector<int>{850, 850, 620, 300}));

    const auto liste = agac.icSiraListe();
    assert(liste[0].tur == 15);
    assert(liste[1].tur == 18);
}

void testAlgoritmalar() {
    const std::vector<int> sayilar = {4, 9, 2, 11, 7};
    const int* ilkBuyuk = bul(sayilar, [](int x) { return x > 8; });
    assert(ilkBuyuk != nullptr && *ilkBuyuk == 9);
    assert(bul(sayilar, [](int x) { return x > 100; }) == nullptr);

    const auto ciftler = filtrele(sayilar, [](int x) { return x % 2 == 0; });
    assert((ciftler == std::vector<int>{4, 2}));

    const int* enKucukTek = enKucuguBul(
        sayilar,
        [](int x) { return x; },
        [](int x) { return x % 2 != 0; });
    assert(enKucukTek != nullptr && *enKucukTek == 7);
}

void testSeviyeDogrulama() {
    const auto seviyeler = yerlesikSeviyeler();
    assert(seviyeler.size() >= 2);
    for (const auto& s : seviyeler) {
        seviyeyiDogrula(s.satirlar);
    }

    bool yakalandi = false;
    try {
        seviyeyiDogrula({
            "######",
            "#@..>#",
            "#.##",
            "######"
        });
    } catch (const GecersizSeviye& e) {
        yakalandi = true;
        assert(e.satirNo() == 3);
        assert(!e.neden().empty());
    }
    assert(yakalandi);

    yakalandi = false;
    try {
        seviyeyiDogrula({
            "#####",
            "#@..#",
            "#####"
        });
    } catch (const GecersizSeviye& e) {
        yakalandi = true;
        assert(e.satirNo() == 0);
    }
    assert(yakalandi);

    yakalandi = false;
    try {
        seviyeyiDogrula({
            "#####",
            "#@X>#",
            "#####"
        });
    } catch (const GecersizSeviye& e) {
        yakalandi = true;
        assert(e.satirNo() == 2);
    }
    assert(yakalandi);

    Oyun oyun(42);
    oyun.seviyeYukle(seviyeler[0].satirlar, "Saglam", 42);
    bool yuklemeHatasi = false;
    try {
        oyun.seviyeYukle({"###", "#@"}, "Bozuk", 42);
    } catch (const GecersizSeviye& e) {
        yuklemeHatasi = true;
        assert(e.satirNo() == 2);
    }
    assert(yuklemeHatasi);
    assert(oyun.seviyeAdi() == "Saglam");
    assert(oyun.harita().genislik() == 12);
}

void testCanavarlarVeBFS() {
    std::mt19937 motor(42);

    Izgara<char> duz(6, 3, '.');
    Goblin g1(Konum{4, 1});
    assert(g1.hamleSec(Konum{2, 1}, duz, motor) == (Konum{3, 1}));

    Izgara<char> kapali(5, 3, '#');
    kapali[Konum{1, 1}] = '.';
    kapali[Konum{3, 1}] = '.';
    Goblin g2(Konum{3, 1});
    assert(g2.hamleSec(Konum{1, 1}, kapali, motor) == (Konum{3, 1}));

    Izgara<char> labirent(5, 4, '#');
    labirent[Konum{1, 1}] = '.';
    labirent[Konum{3, 1}] = '.';
    labirent[Konum{1, 2}] = '.';
    labirent[Konum{2, 2}] = '.';
    labirent[Konum{3, 2}] = '.';
    Goblin akilliGoblin(Konum{3, 1});
    const Konum bfsAdim = akilliGoblin.hamleSec(Konum{1, 1}, labirent, motor);
    assert(bfsAdim == (Konum{3, 2}));

    Izgara<char> arena(7, 3, '.');
    Ejderha ejderha(Konum{3, 1});
    assert(ejderha.hamleSec(Konum{1, 1}, arena, motor) == (Konum{3, 1}));
    assert(ejderha.saldirabilirMi(Konum{1, 1}, arena));
    assert(ejderha.saldirabilirMi(Konum{2, 1}, arena));
    assert(!ejderha.saldirabilirMi(Konum{0, 1}, arena));
    arena[Konum{2, 1}] = '#';
    assert(!ejderha.saldirabilirMi(Konum{1, 1}, arena));

    std::mt19937 m1(12345);
    std::mt19937 m2(12345);
    Iskelet iskelet(Konum{3, 1});
    for (int i = 0; i < 10; ++i) {
        assert(iskelet.hamleSec(Konum{1, 1}, duz, m1) ==
               iskelet.hamleSec(Konum{1, 1}, duz, m2));
    }
}

void testEsyaVeCanta() {
    Oyuncu o(Konum{1, 1}, 20, 3);
    o.hasarAl(10);
    assert(o.can() == 10);

    o.esyaEkle(std::make_unique<Iksir>("Küçük iksir", 5));
    o.esyaEkle(std::make_unique<Silah>("Demir kılıç", 2));
    assert(o.cantaBoyutu() == 2);

    o.esyaKullan(0);
    assert(o.can() == 15);
    assert(o.cantaBoyutu() == 1);

    o.esyaKullan(0);
    assert(o.guc() == 5);
    assert(o.cantaBoyutu() == 1);

    o.esyaKullan(0);
    assert(o.guc() == 5);

    assert(o.esyaKullan(99).empty());
}

void testOyunDongusuDeterminizmVeSorgular() {
    const std::vector<std::string> miniHarita = {
        "#######",
        "#@!.g>#",
        "#######"
    };

    Oyun oyun(42);
    oyun.seviyeYukle(miniHarita, "Mini Test", 42);
    assert(oyun.canavarlar().size() == 1);
    assert(oyun.yerEsyalari().size() == 1);

    assert(oyun.enYakinCanavar() != nullptr);
    assert(oyun.enYakinCanavar()->sembol() == 'g');
    assert(oyun.gorusMesafesindekiler(3).size() == 1);
    assert(oyun.gorusMesafesindekiler(2).empty());

    assert(oyun.turOyna('d'));
    assert(oyun.oyuncu().konum() == (Konum{2, 1}));
    assert(oyun.oyuncu().cantaBoyutu() == 1);
    assert(oyun.yerEsyalari().empty());
    assert(oyun.canavarlar()[0]->konum() == (Konum{3, 1}));

    assert(oyun.turOyna('d'));
    assert(oyun.turOyna('d'));
    assert(oyun.turOyna('d'));
    assert(oyun.canavarlar().empty());

    assert(oyun.mesajlar().boyut() <= Oyun::MAKS_MESAJ);

    assert(oyun.turOyna('d'));
    assert(oyun.turOyna('d'));
    assert(oyun.turOyna('d'));
    assert(oyun.durum() == OyunDurumu::Kazandi);

    const auto seviyeler = yerlesikSeviyeler();
    Oyun a(777);
    Oyun b(777);
    a.seviyeYukle(seviyeler[0].satirlar, "Seviye 1", 777);
    b.seviyeYukle(seviyeler[0].satirlar, "Seviye 1", 777);

    const std::string komutlar = "ggddddbbkkdd";
    for (char c : komutlar) {
        a.turOyna(c);
        b.turOyna(c);
    }

    assert(a.oyuncu().konum() == b.oyuncu().konum());
    assert(a.oyuncu().can() == b.oyuncu().can());
    assert(a.tur() == b.tur());
    assert(a.canavarlar().size() == b.canavarlar().size());
    for (std::size_t i = 0; i < a.canavarlar().size(); ++i) {
        assert(a.canavarlar()[i]->konum() == b.canavarlar()[i]->konum());
        assert(a.canavarlar()[i]->can() == b.canavarlar()[i]->can());
    }
}

void testInisiyatifSirasi() {
    const std::vector<std::string> arena = {
        "#######",
        "#E.@g>#",
        "#######"
    };

    Oyun oyun(42);
    oyun.seviyeYukle(arena, "Inisiyatif Test", 42);
    oyun.turOyna('k');

    std::vector<std::string> mesajListesi;
    for (const auto& m : oyun.mesajlar()) {
        mesajListesi.push_back(m);
    }
    assert(mesajListesi.size() >= 2);
    const std::string& sondanIkinci = mesajListesi[mesajListesi.size() - 2];
    const std::string& sonMesaj = mesajListesi.back();
    assert(sondanIkinci.find("Goblin") != std::string::npos);
    assert(sonMesaj.find("Ejderha") != std::string::npos);
}

void testKaydetVeYukle() {
    const auto seviyeler = yerlesikSeviyeler();
    const std::string geciciDosya = "test_zindan_kayit_gecici.sav";

    Oyun orijinal(99);
    orijinal.seviyeYukle(seviyeler[0].satirlar, seviyeler[0].ad, 99);
    orijinal.turOyna('g');
    orijinal.turOyna('g');
    orijinal.turOyna('d');
    orijinal.turOyna('d');
    orijinal.kaydet(geciciDosya);

    Oyun yuklenen(1);
    yuklenen.yukle(geciciDosya);

    assert(yuklenen.tur() == orijinal.tur());
    assert(yuklenen.oyuncu().konum() == orijinal.oyuncu().konum());
    assert(yuklenen.oyuncu().can() == orijinal.oyuncu().can());
    assert(yuklenen.oyuncu().cantaBoyutu() == orijinal.oyuncu().cantaBoyutu());
    assert(yuklenen.canavarlar().size() == orijinal.canavarlar().size());

    for (char c : std::string("dddbbg")) {
        orijinal.turOyna(c);
        yuklenen.turOyna(c);
    }
    assert(yuklenen.oyuncu().konum() == orijinal.oyuncu().konum());
    assert(yuklenen.oyuncu().can() == orijinal.oyuncu().can());
    assert(yuklenen.canavarlar().size() == orijinal.canavarlar().size());
    for (std::size_t i = 0; i < orijinal.canavarlar().size(); ++i) {
        assert(yuklenen.canavarlar()[i]->konum() == orijinal.canavarlar()[i]->konum());
        assert(yuklenen.canavarlar()[i]->can() == orijinal.canavarlar()[i]->can());
    }

    bool bozukKayitYakalandi = false;
    try {
        yuklenen.yukle("olmayan_dosya_xyz.sav");
    } catch (const GecersizSeviye&) {
        bozukKayitYakalandi = true;
    }
    assert(bozukKayitYakalandi);
    assert(yuklenen.tur() == orijinal.tur());

    std::remove(geciciDosya.c_str());
}

}

int main() {
    testKonumVeYon();
    testIzgara();
    testKuyruk();
    testObek();
    testIkiliAramaAgaci();
    testAlgoritmalar();
    testSeviyeDogrulama();
    testCanavarlarVeBFS();
    testEsyaVeCanta();
    testOyunDongusuDeterminizmVeSorgular();
    testInisiyatifSirasi();
    testKaydetVeYukle();

    std::cout << "Tüm Zindan Kaşifi testleri başarıyla geçti! (12/12)\n";
    return 0;
}
