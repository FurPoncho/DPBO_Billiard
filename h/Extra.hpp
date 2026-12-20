#pragma once
#include <sfml/Graphics.hpp>
#include <sfml/Audio.hpp>
#include <array>
#include <string>
#include <memory>
#include <vector>

#include "not_our_h/Lubang.hpp"
#include "not_our_h/Koordinat.hpp"
#include "not_our_h/Bola.hpp"





namespace extra {
constexpr float RADIUS_BOLA = 18.f; // was 20, we make it 18 for test

sf::Color warnaDasar(int nomor) {
    switch (nomor) {
        case 1: return sf::Color(255, 205, 0);
        case 2: return sf::Color(0, 70, 180);
        case 3: return sf::Color(210, 30, 30);
        case 4: return sf::Color(90, 40, 140);
        case 5: return sf::Color(240, 120, 20);
        case 6: return sf::Color(0, 120, 60);
        case 7: return sf::Color(120, 20, 30);
        default: return sf::Color::Black;
    }
}

sf::Color warnaBola(int nomor) {
    if (nomor == 8) return sf::Color(20, 20, 20);
    if (nomor <= 7) return warnaDasar(nomor);
    sf::Color c = warnaDasar(nomor - 8);
    auto cerah = [](std::uint8_t v) { return static_cast<std::uint8_t>(v + (255 - v) * 0.55f); };
    return sf::Color(cerah(c.r), cerah(c.g), cerah(c.b));
}

std::string namaBola(int nomor) {
    if (nomor == 0) return "Bola Putih";
    if (nomor == 8) return "Bola 8";
    return (nomor < 8 ? "Bola Polos " : "Bola Stripes ") + std::to_string(nomor);
}

std::string formatWaktu(float detik) {
    int totalDetik = static_cast<int>(detik);
    int menit = totalDetik / 60;
    int sisaDetik = totalDetik % 60;
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << menit << ":"
        << std::setw(2) << std::setfill('0') << sisaDetik;
    return oss.str();
}

const int FORMASI[5][5] = {
    { 1 },
    { 9, 7 },
    { 12, 8, 2 },
    { 10, 6, 13, 3 },
    { 4, 14, 15, 5, 11 }
};

void susunBola(std::vector<Bola>& daftarBola, const Meja* meja,
               Koordinat titikAwalPutih, Koordinat titikApex,
               const std::array<const sf::Texture*, 16>& tekstur, float arah) {
    daftarBola.reserve(16);
    daftarBola.clear();

    daftarBola.emplace_back(titikAwalPutih, RADIUS_BOLA, sf::Color::White,
                            namaBola(0), 0, meja, tekstur[0]);

    const float jarakKolom = std::sqrt(3.f) * RADIUS_BOLA;
    const float jarakBola  = 2.f * RADIUS_BOLA + 0.5f;

    for (int kolom = 0; kolom < 5; ++kolom) {
        const int jumlah = kolom + 1;
        for (int k = 0; k < jumlah; ++k) {
            const int nomor = FORMASI[kolom][k];
            const float x = titikApex.x + arah * kolom * (jarakKolom + 0.5f);
            const float y = titikApex.y + (k - kolom / 2.f) * jarakBola;
            daftarBola.emplace_back(Koordinat(x, y), RADIUS_BOLA, warnaBola(nomor),
                                    namaBola(nomor), nomor, meja, tekstur[nomor]);
        }
    }
}

struct EfekSuara {
    sf::SoundBuffer bufPukul;
    sf::SoundBuffer bufPantul;
    sf::SoundBuffer bufMasuk;

    std::optional<sf::Sound> pukul;
    std::optional<sf::Sound> pantul;
    std::optional<sf::Sound> masuk;

    bool muat(const std::string& pathPukul, const std::string& pathPantul, const std::string& pathMasuk) {
        if (!bufPukul.loadFromFile(pathPukul) ||
            !bufPantul.loadFromFile(pathPantul) ||
            !bufMasuk.loadFromFile(pathMasuk)) {
            std::cerr << "[AUDIO] Gagal memuat salah satu file efek suara.\n";
            return false;
        }
        pukul.emplace(bufPukul);
        pantul.emplace(bufPantul);
        masuk.emplace(bufMasuk);
        return true;
    }
};

bool prosesTabrakanSemuaBola(std::vector<Bola>& daftarBola) {
    bool adaTabrakan = false;
    for (size_t i = 0; i < daftarBola.size(); ++i) {
        if (!daftarBola[i].isAktif()) continue;
        for (size_t j = i + 1; j < daftarBola.size(); ++j) {
            if (!daftarBola[j].isAktif()) continue;
            if (daftarBola[i].cekTabrakanBola(daftarBola[j])) {
                adaTabrakan = true;
            }
        }
    }
    return adaTabrakan;
}

int prosesBolaMasukLubang(std::vector<Bola>& daftarBola, const std::vector<Lubang>& daftarLubang,
                          Koordinat titikAwalPutih) {
    int jumlahMasuk = 0;

    for (size_t i = 0; i < daftarBola.size(); ++i) {
        Bola& bola = daftarBola[i];
        if (!bola.isAktif()) continue;

        for (size_t l = 0; l < daftarLubang.size(); ++l) {
            if (daftarLubang[l].Apakah_bola_masuk(bola)) {
                bola.setKecepatan({0.f, 0.f});
                ++jumlahMasuk;

                if (bola.getNomor() == 0) {
                    bola.setposisi(titikAwalPutih);
                } else {
                    bola.setStatus(false); // <-- Ini yang membuat isAktif() menjadi false
                }
                break;
            }
        }
    }
    return jumlahMasuk;
}

int hitungBolaAktif(const std::vector<Bola>& daftarBola) {
    int jumlah = 0;
    for (size_t i = 0; i < daftarBola.size(); ++i) {
        if (daftarBola[i].isAktif()) ++jumlah;
    }
    return jumlah;
}

    
};