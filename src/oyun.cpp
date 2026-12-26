#include "oyun.hpp"

#include "algoritmalar.hpp"
#include "ejderha.hpp"
#include "goblin.hpp"
#include "hatalar.hpp"
#include "iksir.hpp"
#include "iskelet.hpp"
#include "obek.hpp"
#include "seviye.hpp"
#include "silah.hpp"

#include <cctype>
#include <fstream>
#include <sstream>
#include <utility>

namespace zindan {

namespace {

struct InisiyatifKaydi {
    int hiz = 0;
    std::size_t indeks = 0;

    bool operator<(const InisiyatifKaydi& diger) const noexcept {
        if (hiz != diger.hiz) {
            return hiz < diger.hiz;
        }
        return indeks > diger.indeks;
    }
};

std::string satirOkuZorunlu(std::ifstream& dosya, int& satirNo, const std::string& alanAdi) {
    std::string satir;
    if (!std::getline(dosya, satir)) {
        throw GecersizSeviye(satirNo, "Kayit dosyasi eksik: " + alanAdi + " okunamadi.");
    }
    ++satirNo;
    if (!satir.empty() && satir.back() == '\r') {
        satir.pop_back();
    }
    return satir;
}

}

Oyun::Oyun(unsigned int tohum)
    : motor_(tohum), tohum_(tohum) {}

void Oyun::seviyeYukle(const std::vector<std::string>& satirlar,
                       std::string seviyeAdi,
                       unsigned int tohum) {
    seviyeyiDogrula(satirlar);

    const int yukseklik = static_cast<int>(satirlar.size());
    const int genislik = static_cast<int>(satirlar.front().size());

    Izgara<char> yeniHarita(genislik, yukseklik, '.');
    Oyuncu yeniOyuncu;
    std::vector<std::unique_ptr<Canavar>> yeniCanavarlar;
    std::vector<YerEsyasi> yeniYerEsyalari;

    for (int y = 0; y < yukseklik; ++y) {
        const std::string& satir = satirlar[static_cast<std::size_t>(y)];
        for (int x = 0; x < genislik; ++x) {
            const Konum k{x, y};
            const char c = satir[static_cast<std::size_t>(x)];
            switch (c) {
                case '#':
                case '>':
                case '.':
                    yeniHarita[k] = c;
                    break;
                case '@':
                    yeniOyuncu = Oyuncu(k, 20, 3);
                    yeniHarita[k] = '.';
                    break;
                case 'g':
                    yeniCanavarlar.push_back(std::make_unique<Goblin>(k));
                    yeniHarita[k] = '.';
                    break;
                case 's':
                    yeniCanavarlar.push_back(std::make_unique<Iskelet>(k));
                    yeniHarita[k] = '.';
                    break;
                case 'E':
                    yeniCanavarlar.push_back(std::make_unique<Ejderha>(k));
                    yeniHarita[k] = '.';
                    break;
                case '!':
                    yeniYerEsyalari.push_back({k, std::make_unique<Iksir>()});
                    yeniHarita[k] = '.';
                    break;
                case '/':
                    yeniYerEsyalari.push_back({k, std::make_unique<Silah>()});
                    yeniHarita[k] = '.';
                    break;
                default:
                    break;
            }
        }
    }

    seviyeAdi_ = std::move(seviyeAdi);
    harita_ = std::move(yeniHarita);
    oyuncu_ = std::move(yeniOyuncu);
    canavarlar_ = std::move(yeniCanavarlar);
    yerEsyalari_ = std::move(yeniYerEsyalari);
    mesajlar_.temizle();
    tohum_ = tohum;
    motor_.seed(tohum_);
    tur_ = 0;
    puan_ = 0;
    durum_ = OyunDurumu::DevamEdiyor;

    mesajEkle("Zindana hoş geldin! Çıkış '>' hedefine ulaş.");
}

void Oyun::dosyadanSeviyeYukle(const std::string& dosyaYolu, unsigned int tohum) {
    const std::vector<std::string> satirlar = dosyadanSeviyeOku(dosyaYolu);
    seviyeYukle(satirlar, "Dosya: " + dosyaYolu, tohum);
}

bool Oyun::turOyna(char komut) {
    if (durum_ != OyunDurumu::DevamEdiyor) {
        return false;
    }

    const char k = static_cast<char>(std::tolower(static_cast<unsigned char>(komut)));
    if (k == 'q') {
        durum_ = OyunDurumu::CikisYapildi;
        mesajEkle("Zindandan ayrıldın.");
        return true;
    }

    Yon yon = Yon::Kuzey;
    switch (k) {
        case 'k': yon = Yon::Kuzey; break;
        case 'g': yon = Yon::Guney; break;
        case 'd': yon = Yon::Dogu;  break;
        case 'b': yon = Yon::Bati;  break;
        default:
            return false;
    }

    ++tur_;
    const Konum hedef = oyuncu_.konum() + adim(yon);

    if (!harita_.icindeMi(hedef) || harita_[hedef] == '#') {
        mesajEkle("Duvara çarptın.");
    } else if (Canavar* canavar = konumdaCanavarBul(hedef); canavar != nullptr) {
        canavar->hasarAl(oyuncu_.guc());
        if (canavar->yasiyorMu()) {
            mesajEkle(canavar->ad() + "'e " + std::to_string(oyuncu_.guc()) +
                      " hasar verdin (kalan can " + std::to_string(canavar->can()) + ").");
        } else {
            puan_ += canavar->puanDegeri();
            mesajEkle(canavar->ad() + " yenildi! (+" +
                      std::to_string(canavar->puanDegeri()) + " puan)");
        }
    } else {
        oyuncu_.konumAyarla(hedef);
        yerdekiEsyayiAl(hedef);

        if (harita_[hedef] == '>') {
            durum_ = OyunDurumu::Kazandi;
            const int bonus = 500 + oyuncu_.can() * 10;
            puan_ += bonus;
            mesajEkle("Çıkışa ulaştın! Seviyeyi kazandın! (+" +
                      std::to_string(bonus) + " puan)");
            oluCanavarlariTemizle();
            return true;
        }
    }

    oluCanavarlariTemizle();
    canavarTurlariniOynat();
    oluCanavarlariTemizle();

    if (!oyuncu_.yasiyorMu()) {
        durum_ = OyunDurumu::Kaybetti;
        mesajEkle("Canın tükendi! Zindanda yenildin.");
    }

    return true;
}

bool Oyun::esyaKullanVeTurIlerle(std::size_t cantaSirasi) {
    if (durum_ != OyunDurumu::DevamEdiyor || cantaSirasi >= oyuncu_.cantaBoyutu()) {
        return false;
    }

    const std::string sonucMesaji = oyuncu_.esyaKullan(cantaSirasi);
    if (sonucMesaji.empty()) {
        return false;
    }

    ++tur_;
    mesajEkle(sonucMesaji);

    canavarTurlariniOynat();
    oluCanavarlariTemizle();

    if (!oyuncu_.yasiyorMu()) {
        durum_ = OyunDurumu::Kaybetti;
        mesajEkle("Canın tükendi! Zindanda yenildin.");
    }
    return true;
}

const Canavar* Oyun::enYakinCanavar() const {
    const Konum oyuncuKonum = oyuncu_.konum();
    return enKucuguBul(
        canavarlar_,
        [oyuncuKonum](const Canavar& c) {
            return manhattanUzaklik(oyuncuKonum, c.konum());
        },
        [](const Canavar& c) {
            return c.yasiyorMu();
        });
}

std::vector<const Canavar*> Oyun::gorusMesafesindekiler(int menzil) const {
    const Konum oyuncuKonum = oyuncu_.konum();
    return filtrele(
        canavarlar_,
        [oyuncuKonum, menzil](const Canavar& c) {
            return c.yasiyorMu() && manhattanUzaklik(oyuncuKonum, c.konum()) <= menzil;
        });
}

std::string Oyun::radarRaporu(int gorusMesafesi) const {
    std::ostringstream os;
    const Canavar* enYakin = enYakinCanavar();
    if (enYakin == nullptr) {
        os << "En yakın canavar: Yok (tüm canavarlar temizlendi).\n";
    } else {
        const int mesafe = manhattanUzaklik(oyuncu_.konum(), enYakin->konum());
        os << "En yakın canavar: " << enYakin->ad() << " " << enYakin->konum()
           << " (uzaklık: " << mesafe << ", can: " << enYakin->can()
           << ", hız: " << enYakin->hiz() << ")\n";
    }

    const auto gorunenler = gorusMesafesindekiler(gorusMesafesi);
    os << "Görüş mesafesindekiler (<= " << gorusMesafesi << " kare): ";
    if (gorunenler.empty()) {
        os << "Yok.\n";
    } else {
        os << gorunenler.size() << " canavar -> ";
        for (std::size_t i = 0; i < gorunenler.size(); ++i) {
            if (i > 0) {
                os << ", ";
            }
            const Canavar* c = gorunenler[i];
            os << c->ad() << " " << c->konum()
               << " (can " << c->can() << ")";
        }
        os << '\n';
    }
    return os.str();
}

void Oyun::kaydet(const std::string& dosyaYolu) const {
    std::ofstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        throw GecersizSeviye(0, "Kayit dosyasi yazilamadi: " + dosyaYolu);
    }

    dosya << "ZINDAN_KAYIT_V1\n";
    dosya << seviyeAdi_ << '\n';
    dosya << tur_ << ' ' << puan_ << ' ' << tohum_ << ' '
          << static_cast<int>(durum_) << '\n';
    dosya << motor_ << '\n';

    dosya << harita_.genislik() << ' ' << harita_.yukseklik() << '\n';
    for (int y = 0; y < harita_.yukseklik(); ++y) {
        for (int x = 0; x < harita_.genislik(); ++x) {
            dosya << harita_[Konum{x, y}];
        }
        dosya << '\n';
    }

    dosya << oyuncu_.konum().x << ' ' << oyuncu_.konum().y << ' '
          << oyuncu_.can() << ' ' << oyuncu_.maksCan() << ' '
          << oyuncu_.guc() << '\n';

    dosya << oyuncu_.cantaBoyutu() << '\n';
    for (const auto& esya : oyuncu_.canta()) {
        dosya << esya->serilestir() << '\n';
    }

    dosya << yerEsyalari_.size() << '\n';
    for (const auto& yer : yerEsyalari_) {
        dosya << yer.konum.x << ' ' << yer.konum.y << '\n';
        dosya << yer.esya->serilestir() << '\n';
    }

    dosya << canavarlar_.size() << '\n';
    for (const auto& c : canavarlar_) {
        dosya << c->turEtiketi() << ' ' << c->konum().x << ' '
              << c->konum().y << ' ' << c->can() << '\n';
    }

    dosya << mesajlar_.boyut() << '\n';
    for (const auto& ileti : mesajlar_) {
        dosya << ileti << '\n';
    }
}

void Oyun::yukle(const std::string& dosyaYolu) {
    std::ifstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        throw GecersizSeviye(0, "Kayit dosyasi acilamadi: " + dosyaYolu);
    }

    int satirNo = 0;
    const std::string baslik = satirOkuZorunlu(dosya, satirNo, "baslik");
    if (baslik != "ZINDAN_KAYIT_V1") {
        throw GecersizSeviye(satirNo, "Bilinmeyen kayit dosyasi bicimi.");
    }

    std::string yeniAd = satirOkuZorunlu(dosya, satirNo, "seviye adi");

    int yeniTur = 0;
    int yeniPuan = 0;
    unsigned int yeniTohum = 42;
    int durumKodu = 0;
    {
        std::istringstream ss(satirOkuZorunlu(dosya, satirNo, "oyun meta"));
        if (!(ss >> yeniTur >> yeniPuan >> yeniTohum >> durumKodu) ||
            durumKodu < 0 || durumKodu > 3) {
            throw GecersizSeviye(satirNo, "Oyun meta verisi bozuk.");
        }
    }

    std::mt19937 yeniMotor;
    {
        std::istringstream ss(satirOkuZorunlu(dosya, satirNo, "mt19937 durumu"));
        if (!(ss >> yeniMotor)) {
            throw GecersizSeviye(satirNo, "Rastgele sayi motoru durumu bozuk.");
        }
    }

    int genislik = 0;
    int yukseklik = 0;
    {
        std::istringstream ss(satirOkuZorunlu(dosya, satirNo, "harita boyutlari"));
        if (!(ss >> genislik >> yukseklik) || genislik <= 0 || yukseklik <= 0) {
            throw GecersizSeviye(satirNo, "Harita boyutlari gecersiz.");
        }
    }

    Izgara<char> yeniHarita(genislik, yukseklik, '.');
    for (int y = 0; y < yukseklik; ++y) {
        const std::string satir = satirOkuZorunlu(dosya, satirNo, "harita satiri");
        if (static_cast<int>(satir.size()) != genislik) {
            throw GecersizSeviye(satirNo, "Harita satir uzunlugu uyusmuyor.");
        }
        for (int x = 0; x < genislik; ++x) {
            yeniHarita[Konum{x, y}] = satir[static_cast<std::size_t>(x)];
        }
    }

    Oyuncu yeniOyuncu;
    {
        int ox = 0;
        int oy = 0;
        int can = 0;
        int maksCan = 0;
        int guc = 0;
        std::istringstream ss(satirOkuZorunlu(dosya, satirNo, "oyuncu durumu"));
        if (!(ss >> ox >> oy >> can >> maksCan >> guc)) {
            throw GecersizSeviye(satirNo, "Oyuncu verisi bozuk.");
        }
        yeniOyuncu.durumAyarla(Konum{ox, oy}, can, maksCan, guc);
    }

    std::size_t cantaSayisi = 0;
    {
        std::istringstream ss(satirOkuZorunlu(dosya, satirNo, "canta sayisi"));
        if (!(ss >> cantaSayisi)) {
            throw GecersizSeviye(satirNo, "Canta sayisi gecersiz.");
        }
    }
    for (std::size_t i = 0; i < cantaSayisi; ++i) {
        const std::string esyaSatiri = satirOkuZorunlu(dosya, satirNo, "canta esyasi");
        try {
            yeniOyuncu.esyaEkle(Esya::coz(esyaSatiri));
        } catch (const std::exception& e) {
            throw GecersizSeviye(satirNo, e.what());
        }
    }

    std::size_t yerSayisi = 0;
    {
        std::istringstream ss(satirOkuZorunlu(dosya, satirNo, "yer esya sayisi"));
        if (!(ss >> yerSayisi)) {
            throw GecersizSeviye(satirNo, "Yer esya sayisi gecersiz.");
        }
    }
    std::vector<YerEsyasi> yeniYerEsyalari;
    yeniYerEsyalari.reserve(yerSayisi);
    for (std::size_t i = 0; i < yerSayisi; ++i) {
        int ex = 0;
        int ey = 0;
        {
            std::istringstream ss(satirOkuZorunlu(dosya, satirNo, "yer esya konumu"));
            if (!(ss >> ex >> ey)) {
                throw GecersizSeviye(satirNo, "Yer esya konumu bozuk.");
            }
        }
        const std::string esyaSatiri = satirOkuZorunlu(dosya, satirNo, "yer esyasi");
        try {
            yeniYerEsyalari.push_back({Konum{ex, ey}, Esya::coz(esyaSatiri)});
        } catch (const std::exception& e) {
            throw GecersizSeviye(satirNo, e.what());
        }
    }

    std::size_t canavarSayisi = 0;
    {
        std::istringstream ss(satirOkuZorunlu(dosya, satirNo, "canavar sayisi"));
        if (!(ss >> canavarSayisi)) {
            throw GecersizSeviye(satirNo, "Canavar sayisi gecersiz.");
        }
    }
    std::vector<std::unique_ptr<Canavar>> yeniCanavarlar;
    yeniCanavarlar.reserve(canavarSayisi);
    for (std::size_t i = 0; i < canavarSayisi; ++i) {
        std::string etiket;
        int cx = 0;
        int cy = 0;
        int ccan = 0;
        std::istringstream ss(satirOkuZorunlu(dosya, satirNo, "canavar kaydi"));
        if (!(ss >> etiket >> cx >> cy >> ccan)) {
            throw GecersizSeviye(satirNo, "Canavar kaydi bozuk.");
        }
        try {
            yeniCanavarlar.push_back(Canavar::turdenOlustur(etiket, Konum{cx, cy}, ccan));
        } catch (const std::exception& e) {
            throw GecersizSeviye(satirNo, e.what());
        }
    }

    std::size_t mesajSayisi = 0;
    {
        std::istringstream ss(satirOkuZorunlu(dosya, satirNo, "mesaj sayisi"));
        if (!(ss >> mesajSayisi)) {
            throw GecersizSeviye(satirNo, "Mesaj sayisi gecersiz.");
        }
    }
    Kuyruk<std::string> yeniMesajlar;
    for (std::size_t i = 0; i < mesajSayisi; ++i) {
        yeniMesajlar.ekle(satirOkuZorunlu(dosya, satirNo, "mesaj satiri"));
        if (yeniMesajlar.boyut() > MAKS_MESAJ) {
            yeniMesajlar.cikar();
        }
    }

    seviyeAdi_ = std::move(yeniAd);
    tur_ = yeniTur;
    puan_ = yeniPuan;
    tohum_ = yeniTohum;
    durum_ = static_cast<OyunDurumu>(durumKodu);
    motor_ = yeniMotor;
    harita_ = std::move(yeniHarita);
    oyuncu_ = std::move(yeniOyuncu);
    yerEsyalari_ = std::move(yeniYerEsyalari);
    canavarlar_ = std::move(yeniCanavarlar);
    mesajlar_ = std::move(yeniMesajlar);
}

void Oyun::ekraniYazdir(std::ostream& os) const {
    os << "\nZindan Kaşifi — " << seviyeAdi_
       << "   Tur " << tur_
       << "   Can " << oyuncu_.can() << "/" << oyuncu_.maksCan()
       << "   Güç " << oyuncu_.guc()
       << "   Çanta: " << oyuncu_.cantaBoyutu()
       << "   Puan: " << puan_ << '\n';

    Izgara<char> gorunum(harita_.genislik(), harita_.yukseklik(), '.');
    for (int y = 0; y < harita_.yukseklik(); ++y) {
        for (int x = 0; x < harita_.genislik(); ++x) {
            const Konum k{x, y};
            gorunum[k] = harita_[k];
        }
    }

    for (const auto& yer : yerEsyalari_) {
        if (gorunum.icindeMi(yer.konum) && yer.esya != nullptr) {
            gorunum[yer.konum] = yer.esya->sembol();
        }
    }

    for (const auto& c : canavarlar_) {
        if (c->yasiyorMu() && gorunum.icindeMi(c->konum())) {
            gorunum[c->konum()] = c->sembol();
        }
    }

    if (gorunum.icindeMi(oyuncu_.konum())) {
        gorunum[oyuncu_.konum()] = '@';
    }

    for (int y = 0; y < gorunum.yukseklik(); ++y) {
        for (int x = 0; x < gorunum.genislik(); ++x) {
            os << gorunum[Konum{x, y}];
        }
        os << '\n';
    }

    for (const auto& ileti : mesajlar_) {
        os << "- " << ileti << '\n';
    }
}

SkorKaydi Oyun::skorKaydiOlustur() const {
    return SkorKaydi{
        seviyeAdi_,
        puan_,
        tur_,
        durum_ == OyunDurumu::Kazandi
    };
}

void Oyun::mesajEkle(std::string ileti) {
    mesajlar_.ekle(std::move(ileti));
    while (mesajlar_.boyut() > MAKS_MESAJ) {
        mesajlar_.cikar();
    }
}

Canavar* Oyun::konumdaCanavarBul(Konum k) {
    for (const auto& c : canavarlar_) {
        if (c->yasiyorMu() && c->konum() == k) {
            return c.get();
        }
    }
    return nullptr;
}

bool Oyun::konumdaBaskaCanavarVarMi(Konum k, std::size_t haricIndeks) const {
    for (std::size_t i = 0; i < canavarlar_.size(); ++i) {
        if (i == haricIndeks) {
            continue;
        }
        if (canavarlar_[i]->yasiyorMu() && canavarlar_[i]->konum() == k) {
            return true;
        }
    }
    return false;
}

void Oyun::yerdekiEsyayiAl(Konum k) {
    for (auto it = yerEsyalari_.begin(); it != yerEsyalari_.end(); ++it) {
        if (it->konum == k) {
            const std::string esyaAdi = it->esya->ad();
            oyuncu_.esyaEkle(std::move(it->esya));
            yerEsyalari_.erase(it);
            puan_ += 25;
            mesajEkle("Yerden " + esyaAdi + " aldın.");
            return;
        }
    }
}

void Oyun::canavarTurlariniOynat() {
    Obek<InisiyatifKaydi> inisiyatif;
    for (std::size_t i = 0; i < canavarlar_.size(); ++i) {
        if (canavarlar_[i]->yasiyorMu()) {
            inisiyatif.ekle(InisiyatifKaydi{canavarlar_[i]->hiz(), i});
        }
    }

    while (!inisiyatif.bosMu() && oyuncu_.yasiyorMu()) {
        const std::size_t idx = inisiyatif.tepe().indeks;
        inisiyatif.cikar();

        Canavar& canavar = *canavarlar_[idx];
        if (!canavar.yasiyorMu()) {
            continue;
        }

        if (canavar.saldirabilirMi(oyuncu_.konum(), harita_)) {
            oyuncu_.hasarAl(canavar.guc());
            mesajEkle(canavar.saldiriMesaji(canavar.guc()));
            continue;
        }

        const Konum hedef = canavar.hamleSec(oyuncu_.konum(), harita_, motor_);
        if (hedef == oyuncu_.konum()) {
            oyuncu_.hasarAl(canavar.guc());
            mesajEkle(canavar.saldiriMesaji(canavar.guc()));
        } else if (harita_.icindeMi(hedef) &&
                   harita_[hedef] != '#' &&
                   !konumdaBaskaCanavarVarMi(hedef, idx)) {
            canavar.konumAyarla(hedef);
        }
    }
}

void Oyun::oluCanavarlariTemizle() {
    std::erase_if(canavarlar_, [](const auto& c) {
        return !c->yasiyorMu();
    });
}

}
