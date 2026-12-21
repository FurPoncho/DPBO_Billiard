#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "Koordinat.hpp"
#include "Bentuk.hpp"
#include "Meja.hpp"
#include "Bola.hpp"
#include "Lubang.hpp"
#include "cue.hpp"
#include "PrediksiBidik.hpp"
#include "game_logic.hpp"

#include <h/Context.hpp>
#include <h/layar.hpp>

namespace gameplay_ui {

constexpr float RADIUS_BOLA = 17.f;

// Geometri sesuai assets/images/table.png (1500x750 px) di posisi (210, 165) pada layar 1920x1080
const Koordinat OFFSET_MEJA(210.f, 165.f);
const float KAIN_KIRI   = OFFSET_MEJA.x + 69.f;
const float KAIN_ATAS   = OFFSET_MEJA.y + 95.f;
const float KAIN_LEBAR  = 1361.f;
const float KAIN_TINGGI = 560.f;

const float GARIS_BREAK_X = KAIN_KIRI + 0.75f * KAIN_LEBAR;
const float FOOT_SPOT_X   = KAIN_KIRI + 0.25f * KAIN_LEBAR;
const float TENGAH_Y      = KAIN_ATAS + KAIN_TINGGI / 2.f;

struct DataLubang {
    float x, y, rTangkap, rMulut;
    const char* nama;
};

const DataLubang DATA_LUBANG[6] = {
    { OFFSET_MEJA.x +   75.f, OFFSET_MEJA.y +  86.f, 35.f, 85.f, "Kiri Atas"    },
    { OFFSET_MEJA.x +  741.f, OFFSET_MEJA.y +  69.f, 31.f, 78.f, "Tengah Atas"  },
    { OFFSET_MEJA.x + 1411.f, OFFSET_MEJA.y +  84.f, 35.f, 85.f, "Kanan Atas"   },
    { OFFSET_MEJA.x +   76.f, OFFSET_MEJA.y + 667.f, 35.f, 85.f, "Kiri Bawah"   },
    { OFFSET_MEJA.x +  741.f, OFFSET_MEJA.y + 680.f, 31.f, 78.f, "Tengah Bawah" },
    { OFFSET_MEJA.x + 1414.f, OFFSET_MEJA.y + 665.f, 35.f, 85.f, "Kanan Bawah"  }
};

inline sf::Color warnaDasar(int nomor) {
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

inline sf::Color warnaBola(int nomor) {
    if (nomor == 8) return sf::Color(20, 20, 20);
    if (nomor <= 7) return warnaDasar(nomor);
    sf::Color c = warnaDasar(nomor - 8);
    auto cerah = [](std::uint8_t v) { return static_cast<std::uint8_t>(v + (255 - v) * 0.55f); };
    return sf::Color(cerah(c.r), cerah(c.g), cerah(c.b));
}

inline std::string namaBola(int nomor) {
    if (nomor == 0) return "Bola Putih";
    if (nomor == 8) return "Bola 8";
    return (nomor < 8 ? "Bola Polos " : "Bola Stripes ") + std::to_string(nomor);
}

inline std::string formatWaktu(float detik) {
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

inline void gambarGarisTebal(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b, float lebar,
                             sf::Color warnaA, sf::Color warnaB) {
    sf::Vector2f d = b - a;
    const float panjang = std::sqrt(d.x * d.x + d.y * d.y);
    if (panjang < 0.5f) return;
    const sf::Vector2f n(-d.y / panjang * lebar * 0.5f, d.x / panjang * lebar * 0.5f);
    sf::VertexArray kotak(sf::PrimitiveType::TriangleStrip, 4);
    kotak[0] = sf::Vertex{a + n, warnaA};
    kotak[1] = sf::Vertex{a - n, warnaA};
    kotak[2] = sf::Vertex{b + n, warnaB};
    kotak[3] = sf::Vertex{b - n, warnaB};
    target.draw(kotak);
}

inline Koordinat jepitKeKain(sf::Vector2f p, bool dibelakangGaris = false) {
    const float xMin = dibelakangGaris ? std::max(KAIN_KIRI + RADIUS_BOLA, GARIS_BREAK_X) : KAIN_KIRI + RADIUS_BOLA;
    const float x = std::max(xMin, std::min(p.x, KAIN_KIRI + KAIN_LEBAR - RADIUS_BOLA));
    const float y = std::max(KAIN_ATAS + RADIUS_BOLA, std::min(p.y, KAIN_ATAS + KAIN_TINGGI - RADIUS_BOLA));
    return Koordinat(x, y);
}

inline void susunBola(std::vector<Bola>& daftarBola, const Meja* meja,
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

} // namespace gameplay_ui

class Layar_Bermain : public Layar {
private:
    std::shared_ptr<Context> the_context;

    // UI State
    bool sedangPause = false;
    bool hoverPause = false;
    float totalDetikBerjalan = 0.f;

    // UI Sprites (from Billiard_Kelompok_4)
    std::vector<sf::Sprite> sprites_ui; // [0] bg, [1] table, [2] p1, [3] p2, [4] pauseBtn
    sf::FloatRect kotakIkonPause;

    // Gameplay objects (from DPBO_Billiard)
    std::unique_ptr<Meja> mejaBilliard;
    std::vector<Lubang> lubangBilliard;
    std::vector<Bola> daftarBola;
    std::unique_ptr<cue> stick;
    std::unique_ptr<GameLogic> wasit;
    GameState stateSebelumnya = GameState::BallsMoving;

    Koordinat titikAwalPutih;
    Koordinat titikApex;
    std::array<const sf::Texture*, 16> ptrBola{};

    // Audio
    gameplay_ui::EfekSuara sfx;
    bool adaAudio = false;

    // HUD & Overlays
    sf::RectangleShape panelGiliran;
    sf::RectangleShape panelSkor;
    sf::RectangleShape panelWaktu;
    sf::RectangleShape panelInfo;
    sf::RectangleShape zonaBelakangGaris;
    sf::CircleShape cincinPenempatan;
    sf::CircleShape bolaHantu;
    sf::VertexArray garisBantu;

    sf::RectangleShape overlayPause;
    sf::RectangleShape panelMenuOverlay;
    sf::RectangleShape tombolResume;
    sf::RectangleShape tombolRestart;
    sf::RectangleShape tombolMenu;

    std::optional<sf::Text> teksGiliran;
    std::optional<sf::Text> teksSkor;
    std::optional<sf::Text> teksWaktu;
    std::optional<sf::Text> teksInfo;
    std::optional<sf::Text> teksOverlayJudul;
    std::optional<sf::Text> teksOverlaySub;
    std::optional<sf::Text> teksResume;
    std::optional<sf::Text> teksRestart;
    std::optional<sf::Text> teksMenu;

    static void centerText(sf::Text& txt, sf::Vector2f pos) {
        auto b = txt.getLocalBounds();
        txt.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
        txt.setPosition(pos);
    }

    void resetPertandingan() {
        wasit = std::make_unique<GameLogic>(lubangBilliard, titikAwalPutih, titikApex);
        stateSebelumnya = GameState::BallsMoving;
        totalDetikBerjalan = 0.f;
        sedangPause = false;
        gameplay_ui::susunBola(daftarBola, mejaBilliard.get(), titikAwalPutih, titikApex, ptrBola, -1.f);
        stick = std::make_unique<cue>(&daftarBola[0], 420.f, 8.f);
        stick->setTexture(&the_context->the_asset->GetTexture(56));
        std::cout << "[SYSTEM] Pertandingan di-restart!\n";
    }

public:
    Layar_Bermain(std::shared_ptr<Context>& context)
        : the_context(context),
          titikAwalPutih(gameplay_ui::GARIS_BREAK_X, gameplay_ui::TENGAH_Y),
          titikApex(gameplay_ui::FOOT_SPOT_X, gameplay_ui::TENGAH_Y),
          garisBantu(sf::PrimitiveType::Lines, 2) {}

    ~Layar_Bermain() override = default;

    void Init() override {
        sedangPause = false;
        hoverPause = false;
        totalDetikBerjalan = 0.f;

        // Load UI Textures
        the_context->the_asset->AddTexture(50, "assets/bg/Layar_Bermain.png");
        the_context->the_asset->AddTexture(51, "assets/UI_Bermain/p1_0.png");
        the_context->the_asset->AddTexture(52, "assets/UI_Bermain/p1_1.png");
        the_context->the_asset->AddTexture(53, "assets/UI_Bermain/p2_0.png");
        the_context->the_asset->AddTexture(54, "assets/UI_Bermain/p2_1.png");
        the_context->the_asset->AddTexture(55, "assets/images/table.png");
        the_context->the_asset->AddTexture(56, "assets/images/cue.png");
        the_context->the_asset->AddTexture(57, "assets/UI_Bermain/pause_Button_0.png");
        the_context->the_asset->AddTexture(58, "assets/UI_Bermain/pause_Button_1.png");

        sprites_ui.clear();
        sf::Sprite sp(the_context->the_asset->GetTexture(50));
        sprites_ui.push_back(sp); // [0] background

        sp.setTexture(the_context->the_asset->GetTexture(55), true);
        sp.setPosition({gameplay_ui::OFFSET_MEJA.x, gameplay_ui::OFFSET_MEJA.y});
        sprites_ui.push_back(sp); // [1] table (1500x750 at 210,165)

        sp.setTexture(the_context->the_asset->GetTexture(51), true);
        sp.setPosition({15.f, 15.f});
        sprites_ui.push_back(sp); // [2] p1

        sp.setTexture(the_context->the_asset->GetTexture(53), true);
        sp.setPosition({1765.f, 925.f});
        sprites_ui.push_back(sp); // [3] p2

        sp.setTexture(the_context->the_asset->GetTexture(57), true);
        sp.setPosition({1770.f, 1.f});
        sprites_ui.push_back(sp); // [4] pause button

        kotakIkonPause = sprites_ui[4].getGlobalBounds();

        // Switch BGM from menu to gameplay
        if (!the_context->the_asset->sounds.empty() &&
            the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing) {
            the_context->the_asset->sounds[0]->stop();
        }
        if (the_context->the_asset->sounds.size() > 1) {
            the_context->the_asset->sounds[1]->setVolume(45);
            the_context->the_asset->sounds[1]->play();
        }

        // Load Ball Textures
        ptrBola.fill(nullptr);
        for (int n = 0; n < 16; ++n) {
            std::string file = (n == 0) ? "assets/images/cue_ball.png"
                                        : "assets/images/ball_" + std::to_string(n) + ".png";
            the_context->the_asset->AddTexture(60 + n, file);
            ptrBola[n] = &the_context->the_asset->GetTexture(60 + n);
        }

        // Setup Meja & Lubang
        mejaBilliard = std::make_unique<Meja>(
            Koordinat(gameplay_ui::KAIN_KIRI, gameplay_ui::KAIN_ATAS),
            gameplay_ui::KAIN_TINGGI, gameplay_ui::KAIN_LEBAR, 40.f);
        mejaBilliard->pasangTekstur(the_context->the_asset->GetTexture(55), gameplay_ui::OFFSET_MEJA);

        lubangBilliard.clear();
        for (int i = 0; i < 6; ++i) {
            const auto& d = gameplay_ui::DATA_LUBANG[i];
            lubangBilliard.emplace_back(Koordinat(d.x, d.y), d.rTangkap, sf::Color::Black, d.nama);
            mejaBilliard->tambahMulutLubang(Koordinat(d.x, d.y), d.rMulut, d.rTangkap);
        }

        // Setup Balls, Cue, and GameLogic
        gameplay_ui::susunBola(daftarBola, mejaBilliard.get(), titikAwalPutih, titikApex, ptrBola, -1.f);
        stick = std::make_unique<cue>(&daftarBola[0], 420.f, 8.f);
        stick->setTexture(&the_context->the_asset->GetTexture(56));

        wasit = std::make_unique<GameLogic>(lubangBilliard, titikAwalPutih, titikApex);
        stateSebelumnya = GameState::BallsMoving;

        // Setup SFX
        adaAudio = sfx.muat(
            "assets/sfx_billiard/bola_hit3.wav",
            "assets/sfx_billiard/bola_tabrak2.wav",
            "assets/sfx_billiard/bola_masuk.wav"
        );

        // Setup HUD Panels & Texts
        const sf::Font& fontHUD = the_context->the_asset->GetFont(10);

        panelGiliran.setSize({430.f, 48.f});
        panelGiliran.setPosition({210.f, 18.f});
        panelGiliran.setFillColor(sf::Color(0, 0, 0, 160));

        panelSkor.setSize({430.f, 64.f});
        panelSkor.setPosition({660.f, 10.f});
        panelSkor.setFillColor(sf::Color(0, 0, 0, 160));

        panelWaktu.setSize({220.f, 48.f});
        panelWaktu.setPosition({1110.f, 18.f});
        panelWaktu.setFillColor(sf::Color(0, 0, 0, 160));

        teksGiliran.emplace(fontHUD, "", 22);
        teksGiliran->setPosition({224.f, 27.f});

        teksSkor.emplace(fontHUD, "", 20);
        teksSkor->setPosition({674.f, 14.f});
        teksSkor->setFillColor(sf::Color::White);

        teksWaktu.emplace(fontHUD, "", 22);
        teksWaktu->setPosition({1128.f, 27.f});
        teksWaktu->setFillColor(sf::Color::White);

        // Ball-in-hand & Aiming Helpers
        panelInfo.setSize({100.f, 42.f});
        panelInfo.setPosition({210.f, 940.f});
        panelInfo.setFillColor(sf::Color(0, 0, 0, 180));

        teksInfo.emplace(fontHUD, "", 21);
        teksInfo->setPosition({224.f, 947.f});
        teksInfo->setFillColor(sf::Color(255, 235, 140));

        zonaBelakangGaris.setSize({gameplay_ui::KAIN_KIRI + gameplay_ui::KAIN_LEBAR - gameplay_ui::GARIS_BREAK_X, gameplay_ui::KAIN_TINGGI});
        zonaBelakangGaris.setPosition({gameplay_ui::GARIS_BREAK_X, gameplay_ui::KAIN_ATAS});
        zonaBelakangGaris.setFillColor(sf::Color(120, 255, 140, 38));

        cincinPenempatan.setRadius(gameplay_ui::RADIUS_BOLA + 5.f);
        cincinPenempatan.setOrigin({gameplay_ui::RADIUS_BOLA + 5.f, gameplay_ui::RADIUS_BOLA + 5.f});
        cincinPenempatan.setFillColor(sf::Color::Transparent);
        cincinPenempatan.setOutlineThickness(3.f);

        bolaHantu.setRadius(gameplay_ui::RADIUS_BOLA);
        bolaHantu.setOrigin({gameplay_ui::RADIUS_BOLA, gameplay_ui::RADIUS_BOLA});
        bolaHantu.setFillColor(sf::Color(255, 255, 255, 35));
        bolaHantu.setOutlineThickness(2.f);
        bolaHantu.setOutlineColor(sf::Color(255, 255, 255, 190));

        // Pause & Game Over Overlay
        overlayPause.setSize({1920.f, 1080.f});
        overlayPause.setFillColor(sf::Color(0, 0, 0, 155));

        panelMenuOverlay.setSize({520.f, 410.f});
        panelMenuOverlay.setPosition({700.f, 320.f});
        panelMenuOverlay.setFillColor(sf::Color(22, 32, 26, 240));
        panelMenuOverlay.setOutlineThickness(3.f);
        panelMenuOverlay.setOutlineColor(sf::Color(215, 175, 65));

        teksOverlayJudul.emplace(fontHUD, "PAUSED", 54);
        teksOverlayJudul->setFillColor(sf::Color(255, 215, 0));
        centerText(*teksOverlayJudul, {960.f, 375.f});

        teksOverlaySub.emplace(fontHUD, "", 22);
        teksOverlaySub->setFillColor(sf::Color(225, 225, 225));
        centerText(*teksOverlaySub, {960.f, 430.f});

        tombolResume.setSize({320.f, 56.f});
        tombolResume.setPosition({800.f, 470.f});
        tombolResume.setFillColor(sf::Color(45, 145, 75));
        teksResume.emplace(fontHUD, "RESUME", 26);
        teksResume->setFillColor(sf::Color::White);
        centerText(*teksResume, {960.f, 498.f});

        tombolRestart.setSize({320.f, 56.f});
        tombolRestart.setPosition({800.f, 545.f});
        tombolRestart.setFillColor(sf::Color(40, 120, 180));
        teksRestart.emplace(fontHUD, "RESTART MATCH", 26);
        teksRestart->setFillColor(sf::Color::White);
        centerText(*teksRestart, {960.f, 573.f});

        tombolMenu.setSize({320.f, 56.f});
        tombolMenu.setPosition({800.f, 620.f});
        tombolMenu.setFillColor(sf::Color(165, 55, 55));
        teksMenu.emplace(fontHUD, "MAIN MENU", 26);
        teksMenu->setFillColor(sf::Color::White);
        centerText(*teksMenu, {960.f, 648.f});
    }

    void Process() override {
        sf::Vector2f posisiDuniaMouse = the_context->the_window->getMousePosition();
        hoverPause = kotakIkonPause.contains(posisiDuniaMouse);

        if (wasit->getState() == GameState::Aiming && !sedangPause) {
            stick->setaktif(true);
            stick->ArahkankeMouse(posisiDuniaMouse);
        }
        if (wasit->isBallInHand()) {
            stick->setaktif(false);
            if (!sedangPause) {
                daftarBola[0].setposisi(gameplay_ui::jepitKeKain(posisiDuniaMouse, wasit->isPlacementBehindLine()));
                daftarBola[0].setKecepatan({0.f, 0.f});
            }
        }

        while (const std::optional event = the_context->the_window->getWindowEvent()) {
            if (event->is<sf::Event::Closed>()) {
                the_context->the_layar->HapusSemua();
            } else if (event->is<sf::Event::Resized>()) {
                the_context->the_window->adjustLetterbox();
            } else if (const auto* pressed_key = event->getIf<sf::Event::KeyPressed>()) {
                switch (pressed_key->scancode) {
                    case sf::Keyboard::Scancode::F11:
                        the_context->the_window->fullScreen();
                        break;
                    case sf::Keyboard::Scancode::P:
                        if (the_context->the_asset->sounds.size() > 1) {
                            auto& bgm = the_context->the_asset->sounds[1];
                            if (bgm->getStatus() == sf::SoundSource::Status::Playing) {
                                bgm->pause();
                            } else {
                                bgm->play();
                            }
                        }
                        break;
                    case sf::Keyboard::Scancode::O:
                    case sf::Keyboard::Scancode::Escape:
                        if (wasit->getState() != GameState::GameOver) {
                            sedangPause = !sedangPause;
                        }
                        break;
                    default:
                        break;
                }
            } else if (const auto* clicked = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (clicked->button == sf::Mouse::Button::Left) {
                    const sf::Vector2f posisiKlik = the_context->the_window->clickWhere(clicked);
                    const bool isGameOver = (wasit->getState() == GameState::GameOver);

                    if (kotakIkonPause.contains(posisiKlik) && !isGameOver) {
                        sedangPause = !sedangPause;
                    } else if (sedangPause || isGameOver) {
                        if (sedangPause && !isGameOver && tombolResume.getGlobalBounds().contains(posisiKlik)) {
                            sedangPause = false;
                        } else if (tombolRestart.getGlobalBounds().contains(posisiKlik)) {
                            resetPertandingan();
                        } else if (tombolMenu.getGlobalBounds().contains(posisiKlik)) {
                            the_context->the_layar->Hapus();
                            return;
                        }
                    } else if (wasit->isBallInHand()) {
                        if (wasit->placeCueBall(daftarBola, *mejaBilliard,
                                gameplay_ui::jepitKeKain(posisiKlik, wasit->isPlacementBehindLine()))) {
                            std::cout << "[BALL-IN-HAND] Player " << wasit->getCurrentPlayer() << " menaruh bola putih.\n";
                        }
                    } else if (wasit->getState() == GameState::Aiming) {
                        stick->mulaiTarik();
                    }
                }
            } else if (const auto* released = event->getIf<sf::Event::MouseButtonReleased>()) {
                if (released->button == sf::Mouse::Button::Left &&
                    !sedangPause && wasit->getState() == GameState::Aiming) {
                    sf::Vector2f dorongan = stick->lepas_tembak();
                    if (dorongan.x != 0.f || dorongan.y != 0.f) {
                        daftarBola[0].pukul(dorongan);
                        wasit->onShotTaken(daftarBola);
                        if (adaAudio && sfx.pukul) {
                            sfx.pukul->play();
                        }
                    }
                }
            }
        }
    }

    void Update(const sf::Time& deltaTime) override {
        // Update pause button hover sprite
        if (hoverPause) {
            sprites_ui[4].setTexture(the_context->the_asset->GetTexture(58), true);
        } else {
            sprites_ui[4].setTexture(the_context->the_asset->GetTexture(57), true);
        }

        // Update P1 / P2 active turn indicator sprites
        const int curPlayer = wasit->getCurrentPlayer();
        if (curPlayer == 1) {
            sprites_ui[2].setTexture(the_context->the_asset->GetTexture(52), true);
            sprites_ui[2].setPosition({5.f, 5.f});
            sprites_ui[3].setTexture(the_context->the_asset->GetTexture(53), true);
            sprites_ui[3].setPosition({1765.f, 925.f});
        } else {
            sprites_ui[2].setTexture(the_context->the_asset->GetTexture(51), true);
            sprites_ui[2].setPosition({15.f, 15.f});
            sprites_ui[3].setTexture(the_context->the_asset->GetTexture(54), true);
            sprites_ui[3].setPosition({1755.f, 915.f});
        }

        const float dt = deltaTime.asSeconds();
        if (!sedangPause) {
            wasit->update(daftarBola, dt);
            stick->update(dt);
            if (wasit->getState() != GameState::GameOver) {
                totalDetikBerjalan += dt;
            }
        }

        if (wasit->getState() != stateSebelumnya) {
            const GameState stateLama = stateSebelumnya;
            stateSebelumnya = wasit->getState();
            if (stateSebelumnya == GameState::PlacingCue) {
                std::cout << "[FOUL!] " << wasit->getFoulReason() << " -> Player " << wasit->getCurrentPlayer()
                          << " memegang bola putih (ball-in-hand)\n";
            } else if (stateSebelumnya == GameState::Aiming) {
                if (wasit->wasFoul() && stateLama != GameState::PlacingCue) {
                    std::cout << "[FOUL!] " << wasit->getFoulReason() << "\n";
                }
                std::cout << "Giliran Player " << wasit->getCurrentPlayer() << " | "
                          << (wasit->isTableOpen() ? "Meja terbuka"
                              : (wasit->getGrupPemain(wasit->getCurrentPlayer()) == GrupBola::Polos
                                     ? "Grup: Polos (1-7)" : "Grup: Stripes (9-15)"))
                          << " | Skor P1: " << wasit->getScore(1)
                          << " - P2: " << wasit->getScore(2) << "\n";
            } else if (stateSebelumnya == GameState::GameOver) {
                std::cout << "=== GAME OVER === Pemenang: Player " << wasit->getWinner()
                          << " | " << wasit->getGameOverReason()
                          << " (Skor P1: " << wasit->getScore(1)
                          << " - P2: " << wasit->getScore(2) << ")\n";
            }
        }

        // Audio cues for ball collisions and pocketed balls
        const bool adaTabrakanBola = wasit->consumeBallCollision();
        const int  bolaMasuk       = wasit->consumePocketedCount();
        if (adaTabrakanBola && adaAudio && sfx.pantul) {
            sfx.pantul->play();
        }
        if (bolaMasuk > 0 && adaAudio && sfx.masuk) {
            sfx.masuk->play();
        }
    }

    void Draw() override {
        sf::RenderWindow& jendela = the_context->the_window->getRenderWindow();
        jendela.clear(sf::Color(30, 30, 30));

        // 1. UI background, table, player icons, pause button
        for (const auto& sprite : sprites_ui) {
            jendela.draw(sprite);
        }

        // 2. Break line zone (when foul on break)
        if (wasit->isPlacementBehindLine()) {
            jendela.draw(zonaBelakangGaris);
        }

        // 3. Active balls
        for (size_t i = 0; i < daftarBola.size(); ++i) {
            if (daftarBola[i].isAktif()) {
                daftarBola[i].kirim_ke_jendela(jendela);
            }
        }

        // 4. Ball-in-hand placement ring
        if (wasit->isBallInHand()) {
            const Koordinat posBola = daftarBola[0].getposisi();
            const bool valid = wasit->isCuePlacementValid(daftarBola, *mejaBilliard, posBola);
            daftarBola[0].kirim_ke_jendela(jendela);
            cincinPenempatan.setPosition(daftarBola[0].getPosisiSFML());
            cincinPenempatan.setOutlineColor(valid ? sf::Color(90, 255, 120, 230) : sf::Color(255, 80, 80, 230));
            jendela.draw(cincinPenempatan);
        }

        // 5. Cue stick
        stick->kirim_ke_jendela(jendela);

        // 6. Aiming prediction (PrediksiBidik)
        if (wasit->getState() == GameState::Aiming && !sedangPause) {
            sf::Vector2f posisiDuniaMouse = the_context->the_window->getMousePosition();
            sf::Vector2f posisiBolaPutih = daftarBola[0].getPosisiSFML();
            sf::Vector2f arahBidik = posisiDuniaMouse - posisiBolaPutih;
            float panjangArah = std::sqrt(arahBidik.x * arahBidik.x + arahBidik.y * arahBidik.y);
            if (panjangArah > 1.f) {
                sf::Vector2f arahSatuan = arahBidik / panjangArah;
                const float PANJANG_GARIS_BANTU = 1100.f;
                const PrediksiBidik prediksi = hitungPrediksiBidik(daftarBola, *mejaBilliard, arahSatuan);

                if (prediksi.kenaBola) {
                    garisBantu[0].position = posisiBolaPutih;
                    garisBantu[0].color    = sf::Color(255, 255, 255, 200);
                    garisBantu[1].position = prediksi.titikHantu;
                    garisBantu[1].color    = sf::Color(255, 255, 255, 200);
                    jendela.draw(garisBantu);

                    bolaHantu.setPosition(prediksi.titikHantu);
                    jendela.draw(bolaHantu);

                    const float panjangTarget = 50.f + 190.f * prediksi.kekuatanTarget;
                    gameplay_ui::gambarGarisTebal(jendela,
                        prediksi.posisiTarget + prediksi.arahTarget * gameplay_ui::RADIUS_BOLA,
                        prediksi.posisiTarget + prediksi.arahTarget * (gameplay_ui::RADIUS_BOLA + panjangTarget),
                        4.f, sf::Color(255, 215, 0, 255), sf::Color(255, 215, 0, 70));

                    if (prediksi.kekuatanPutih > 0.02f) {
                        const float panjangPutih = 35.f + 140.f * prediksi.kekuatanPutih;
                        gameplay_ui::gambarGarisTebal(jendela,
                            prediksi.titikHantu + prediksi.arahPutih * gameplay_ui::RADIUS_BOLA,
                            prediksi.titikHantu + prediksi.arahPutih * (gameplay_ui::RADIUS_BOLA + panjangPutih),
                            3.f, sf::Color(90, 200, 255, 255), sf::Color(90, 200, 255, 70));
                    }
                } else {
                    garisBantu[0].position = posisiBolaPutih;
                    garisBantu[0].color    = sf::Color(255, 255, 255, 180);
                    garisBantu[1].position = posisiBolaPutih + arahSatuan * PANJANG_GARIS_BANTU;
                    garisBantu[1].color    = sf::Color(255, 255, 255, 0);
                    jendela.draw(garisBantu);
                }
            }
        }

        // 7. HUD Panels & Texts
        jendela.draw(panelGiliran);
        jendela.draw(panelSkor);
        jendela.draw(panelWaktu);

        std::string statusGiliran;
        sf::Color warnaGiliran;
        if (wasit->getState() == GameState::GameOver) {
            statusGiliran = "GAME OVER - PEMENANG PLAYER " + std::to_string(wasit->getWinner());
            warnaGiliran  = sf::Color(255, 215, 0);
        } else {
            statusGiliran = "GILIRAN: PLAYER " + std::to_string(wasit->getCurrentPlayer());
            warnaGiliran  = (wasit->getCurrentPlayer() == 1) ? sf::Color(90, 190, 255) : sf::Color(255, 150, 60);
        }
        teksGiliran->setString(statusGiliran);
        teksGiliran->setFillColor(warnaGiliran);
        jendela.draw(*teksGiliran);

        int skorSolid = wasit->getJumlahMasuk(GrupBola::Polos);
        int skorStripe = wasit->getJumlahMasuk(GrupBola::Stripes);
        std::string pemainSolid = "-", pemainStripe = "-";
        for (int p = 1; p <= 2; ++p) {
            GrupBola grupPemainIni = wasit->getGrupPemain(p);
            if (grupPemainIni == GrupBola::Polos) pemainSolid = "P" + std::to_string(p);
            else if (grupPemainIni == GrupBola::Stripes) pemainStripe = "P" + std::to_string(p);
        }
        teksSkor->setString("SOLIDS  (" + pemainSolid  + ")  " + std::to_string(skorSolid)  + "/7\n"
                            "STRIPES (" + pemainStripe + ")  " + std::to_string(skorStripe) + "/7");
        jendela.draw(*teksSkor);

        teksWaktu->setString("Waktu: " + gameplay_ui::formatWaktu(totalDetikBerjalan));
        jendela.draw(*teksWaktu);

        if (wasit->isBallInHand()) {
            teksInfo->setString("FOUL: " + wasit->getFoulReason() + "  |  Player " + std::to_string(wasit->getCurrentPlayer()) +
                                (wasit->isPlacementBehindLine()
                                    ? ": letakkan bola putih di belakang garis (klik kiri)"
                                    : ": letakkan bola putih di mana saja (klik kiri)"));
            panelInfo.setSize({teksInfo->getLocalBounds().size.x + 28.f, 42.f});
            jendela.draw(panelInfo);
            jendela.draw(*teksInfo);
        }

        // 8. Pause / Game Over Overlay
        const bool isGameOver = (wasit->getState() == GameState::GameOver);
        if (sedangPause || isGameOver) {
            jendela.draw(overlayPause);
            jendela.draw(panelMenuOverlay);

            if (isGameOver) {
                teksOverlayJudul->setString("PLAYER " + std::to_string(wasit->getWinner()) + " WINS!");
                teksOverlaySub->setString(wasit->getGameOverReason());
            } else {
                teksOverlayJudul->setString("PAUSED");
                teksOverlaySub->setString("Tekan O / ESC untuk lanjut");
            }
            centerText(*teksOverlayJudul, {960.f, 375.f});
            centerText(*teksOverlaySub, {960.f, 430.f});

            jendela.draw(*teksOverlayJudul);
            jendela.draw(*teksOverlaySub);

            if (!isGameOver) {
                jendela.draw(tombolResume);
                jendela.draw(*teksResume);
            }
            jendela.draw(tombolRestart);
            jendela.draw(*teksRestart);
            jendela.draw(tombolMenu);
            jendela.draw(*teksMenu);
        }

        jendela.display();
    }
};
