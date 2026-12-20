#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <iostream>
#include <optional>
#include <vector>
#include <sstream>
#include <iomanip>

#include "Koordinat.hpp"
#include "Bentuk.hpp"
#include "Meja.hpp"
#include "Bola.hpp"
#include "Lubang.hpp"
#include "cue.hpp"
#include "PrediksiBidik.hpp"
#include "game_logic.hpp"

#include <h/layar.hpp>
#include <h/man_layar.hpp>
#include <h/man_asset.hpp>
#include <h/Game.hpp>






namespace {

constexpr float RADIUS_BOLA = 20.f;

// ====== Geometri sesuai assets/images/table.png (1820x1028 px) ======
const Koordinat OFFSET_MEJA(50.f, 26.f);
const float KAIN_KIRI = OFFSET_MEJA.x + 117.f;    
const float KAIN_ATAS = OFFSET_MEJA.y + 117.f;    
const float KAIN_LEBAR  = 1586.f;
const float KAIN_TINGGI = 794.f;

const float GARIS_BREAK_X = OFFSET_MEJA.x + 1348.f;                  
const float FOOT_SPOT_X   = KAIN_KIRI + 0.25f * KAIN_LEBAR;         
const float TENGAH_Y      = KAIN_ATAS + KAIN_TINGGI / 2.f;           

// rTangkap = radius lubang yang tergambar di table.png (sudut ~46, tengah ~41): bola yang pusatnya sudah
// di atas lubang dihitung masuk. Nilai yang sama juga dipakai Meja untuk menentukan bola yang "menuju lubang".
struct DataLubang { float x, y, rTangkap, rMulut; const char* nama; };
const DataLubang DATA_LUBANG[6] = {
    { OFFSET_MEJA.x +   85.f, OFFSET_MEJA.y +  97.f, 46.f, 110.f, "Kiri Atas"    },
    { OFFSET_MEJA.x + 899.5f, OFFSET_MEJA.y +  74.f, 41.f, 100.f, "Tengah Atas"  },
    { OFFSET_MEJA.x + 1722.f, OFFSET_MEJA.y +  96.f, 46.f, 110.f, "Kanan Atas"   },
    { OFFSET_MEJA.x +   85.f, OFFSET_MEJA.y + 934.f, 46.f, 110.f, "Kiri Bawah"   },
    { OFFSET_MEJA.x + 899.5f, OFFSET_MEJA.y + 953.f, 41.f, 100.f, "Tengah Bawah" },
    { OFFSET_MEJA.x + 1722.f, OFFSET_MEJA.y + 934.f, 46.f, 110.f, "Kanan Bawah"  }
};

bool muatTekstur(sf::Texture& tekstur, const std::string& path) {
    if (!tekstur.loadFromFile(path)) {
        std::cerr << "[ASET] Gagal memuat " << path << " (jalankan program dari folder yang berisi assets/)\n";
        return false;
    }
    tekstur.setSmooth(true);
    return true;
}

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

// Garis tebal berwarna gradasi dari a ke b (primitif Lines di SFML selalu 1 px, terlalu tipis untuk prediksi).
void gambarGarisTebal(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b, float lebar,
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

// Posisi pusat bola putih yang dijepit agar tetap di atas kain (dipakai saat ball-in-hand).
// dibelakangGaris = true (foul saat break): x dibatasi di belakang head string (GARIS_BREAK_X sampai bantalan kanan).
Koordinat jepitKeKain(sf::Vector2f p, bool dibelakangGaris = false) {
    const float xMin = dibelakangGaris ? std::max(KAIN_KIRI + RADIUS_BOLA, GARIS_BREAK_X) : KAIN_KIRI + RADIUS_BOLA;
    const float x = std::max(xMin, std::min(p.x, KAIN_KIRI + KAIN_LEBAR - RADIUS_BOLA));
    const float y = std::max(KAIN_ATAS + RADIUS_BOLA, std::min(p.y, KAIN_ATAS + KAIN_TINGGI - RADIUS_BOLA));
    return Koordinat(x, y);
}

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

const sf::Vector2f UKURAN_LOGIS(1920.f, 1080.f);
const sf::Vector2u UKURAN_JENDELA(1280u, 720u);
const char* const JUDUL_JENDELA = "Simulasi Billiard";

void aturLetterbox(sf::RenderWindow& jendela) {
    const sf::Vector2u ukuran = jendela.getSize();
    if (ukuran.x == 0 || ukuran.y == 0) return;

    const float rasioJendela = static_cast<float>(ukuran.x) / static_cast<float>(ukuran.y);
    const float rasioLogis   = UKURAN_LOGIS.x / UKURAN_LOGIS.y;

    sf::FloatRect viewport({0.f, 0.f}, {1.f, 1.f});
    if (rasioJendela > rasioLogis) {
        viewport.size.x     = rasioLogis / rasioJendela;
        viewport.position.x = (1.f - viewport.size.x) / 2.f;
    } else {
        viewport.size.y     = rasioJendela / rasioLogis;
        viewport.position.y = (1.f - viewport.size.y) / 2.f;
    }

    sf::View tampilan(sf::FloatRect({0.f, 0.f}, UKURAN_LOGIS));
    tampilan.setViewport(viewport);
    jendela.setView(tampilan);
}

void ubahFullscreen(sf::RenderWindow& jendela, bool& sedangFullscreen) {
    sedangFullscreen = !sedangFullscreen;
    if (sedangFullscreen) {
        jendela.create(sf::VideoMode::getDesktopMode(), JUDUL_JENDELA, sf::Style::Default, sf::State::Fullscreen);
    } else {
        jendela.create(sf::VideoMode(UKURAN_JENDELA), JUDUL_JENDELA, sf::Style::Default, sf::State::Windowed);
    }
    jendela.setFramerateLimit(60);
    aturLetterbox(jendela);
}

}  // namespace

// kalo mau jalanin oldmain : ubah 'oldmain' jadi "main" dan ubah 'Main' jadi 'old main'
int main() {
    bool sedangFullscreen = false; 
    sf::RenderWindow Jendela(sf::VideoMode(UKURAN_JENDELA), JUDUL_JENDELA, sf::Style::Default, sf::State::Windowed);
    Jendela.setFramerateLimit(60);
    aturLetterbox(Jendela);

    sf::Texture texLatar, texMeja, texCue;
    std::array<sf::Texture, 16> texBola;
    std::array<const sf::Texture*, 16> ptrBola;
    ptrBola.fill(nullptr);

    const bool adaLatar = muatTekstur(texLatar, "assets/images/background.png");
    const bool adaMeja  = muatTekstur(texMeja,  "assets/images/table.png");
    const bool adaCue   = muatTekstur(texCue,   "assets/images/cue.png");
    for (int n = 0; n < 16; ++n) {
        std::string file = (n == 0) ? "assets/images/cue_ball.png"
                                    : "assets/images/ball_" + std::to_string(n) + ".png";
        if (muatTekstur(texBola[n], file)) ptrBola[n] = &texBola[n];
    }

    std::optional<sf::Sprite> latar;
    if (adaLatar) latar.emplace(texLatar);

    Meja mejaBilliard(Koordinat(KAIN_KIRI, KAIN_ATAS), KAIN_TINGGI, KAIN_LEBAR, 40.f);
    if (adaMeja) mejaBilliard.pasangTekstur(texMeja, OFFSET_MEJA);

    std::vector<Lubang> lubangBilliard;
    for (int i = 0; i < 6; ++i) {
        const DataLubang& d = DATA_LUBANG[i];
        lubangBilliard.emplace_back(Koordinat(d.x, d.y), d.rTangkap, sf::Color::Black, d.nama);
        mejaBilliard.tambahMulutLubang(Koordinat(d.x, d.y), d.rMulut, d.rTangkap);
    }

    Koordinat titikAwalPutih(GARIS_BREAK_X, TENGAH_Y);
    Koordinat titikApex(FOOT_SPOT_X, TENGAH_Y);

    std::vector<Bola> daftarBola;
    susunBola(daftarBola, &mejaBilliard, titikAwalPutih, titikApex, ptrBola, -1.f);

    cue stick(&daftarBola[0], 480.f, 9.f);
    if (adaCue) stick.setTexture(&texCue);
    
    GameLogic wasit(lubangBilliard, titikAwalPutih, titikApex);
    GameState stateSebelumnya = GameState::BallsMoving;
    sf::Clock pewaktu;

    sf::Font fontHUD;
    const bool adaFont = fontHUD.openFromFile("assets/font/ARIAL.TTF");
    if (!adaFont) {
        std::cerr << "[ASET] Gagal memuat assets/font/ARIAL.TTF (HUD teks tidak akan tampil)\n";
    }

    bool sedangPause = false;
    float totalDetikBerjalan = 0.f;

    sf::RectangleShape panelGiliran({420.f, 46.f});
    panelGiliran.setPosition({20.f, 14.f});
    panelGiliran.setFillColor(sf::Color(0, 0, 0, 150));

    sf::RectangleShape panelSkor({430.f, 64.f});
    panelSkor.setPosition({460.f, 10.f});
    panelSkor.setFillColor(sf::Color(0, 0, 0, 150));

    sf::RectangleShape panelWaktu({220.f, 46.f});
    panelWaktu.setPosition({910.f, 14.f});
    panelWaktu.setFillColor(sf::Color(0, 0, 0, 150));

    const float PAUSE_X = 1830.f, PAUSE_Y = 14.f, PAUSE_W = 70.f, PAUSE_H = 46.f;
    sf::RectangleShape panelPause({PAUSE_W, PAUSE_H});
    panelPause.setPosition({PAUSE_X, PAUSE_Y});
    panelPause.setFillColor(sf::Color(0, 0, 0, 150));
    const sf::FloatRect kotakIkonPause({PAUSE_X, PAUSE_Y}, {PAUSE_W, PAUSE_H});

    sf::RectangleShape batangPauseKiri({10.f, 26.f});
    batangPauseKiri.setPosition({PAUSE_X + 20.f, PAUSE_Y + 10.f});
    batangPauseKiri.setFillColor(sf::Color::White);

    sf::RectangleShape batangPauseKanan({10.f, 26.f});
    batangPauseKanan.setPosition({PAUSE_X + 40.f, PAUSE_Y + 10.f});
    batangPauseKanan.setFillColor(sf::Color::White);

    sf::Text teksGiliran(fontHUD, "", 24);
    teksGiliran.setPosition({34.f, 22.f});

    sf::Text teksSkor(fontHUD, "", 20);
    teksSkor.setPosition({472.f, 14.f});
    teksSkor.setFillColor(sf::Color::White);

    sf::Text teksWaktu(fontHUD, "", 24);
    teksWaktu.setPosition({928.f, 22.f});
    teksWaktu.setFillColor(sf::Color::White);

    sf::Text teksPause(fontHUD, "PAUSED", 70);
    teksPause.setFillColor(sf::Color(255, 215, 0));
    const sf::FloatRect batasTeksPause = teksPause.getLocalBounds();
    teksPause.setOrigin({batasTeksPause.position.x + batasTeksPause.size.x / 2.f,
                          batasTeksPause.position.y + batasTeksPause.size.y / 2.f});
    teksPause.setPosition({960.f, 540.f});

    sf::RectangleShape overlayPause({1920.f, 1080.f});
    overlayPause.setFillColor(sf::Color(0, 0, 0, 120));

    sf::VertexArray garisBantu(sf::PrimitiveType::Lines, 2);

    // Ball-in-hand: banner info foul dan cincin penanda posisi bola putih (hijau = valid, merah = tidak valid)
    sf::RectangleShape panelInfo({100.f, 42.f});
    panelInfo.setPosition({20.f, 82.f});
    panelInfo.setFillColor(sf::Color(0, 0, 0, 170));
    sf::Text teksInfo(fontHUD, "", 22);
    teksInfo.setPosition({34.f, 89.f});
    teksInfo.setFillColor(sf::Color(255, 235, 140));
    sf::RectangleShape zonaBelakangGaris({KAIN_KIRI + KAIN_LEBAR - GARIS_BREAK_X, KAIN_TINGGI});
    zonaBelakangGaris.setPosition({GARIS_BREAK_X, KAIN_ATAS});
    zonaBelakangGaris.setFillColor(sf::Color(120, 255, 140, 38));
    sf::CircleShape cincinPenempatan(RADIUS_BOLA + 5.f);
    cincinPenempatan.setOrigin({RADIUS_BOLA + 5.f, RADIUS_BOLA + 5.f});
    cincinPenempatan.setFillColor(sf::Color::Transparent);
    cincinPenempatan.setOutlineThickness(3.f);
    // Prediksi tumbukan: arah bola target (kuning) dan arah bola putih setelah tumbukan (biru), plus bola hantu
    sf::CircleShape bolaHantu(RADIUS_BOLA);
    bolaHantu.setOrigin({RADIUS_BOLA, RADIUS_BOLA});
    bolaHantu.setFillColor(sf::Color(255, 255, 255, 35));
    bolaHantu.setOutlineThickness(2.f);
    bolaHantu.setOutlineColor(sf::Color(255, 255, 255, 190));

    // Tombol Restart
    sf::RectangleShape tombolRestart({250.f, 60.f});
    tombolRestart.setFillColor(sf::Color(40, 160, 40));
    tombolRestart.setPosition({835.f, 650.f});

    sf::Text teksRestart(fontHUD, "RESTART MATCH", 32);
    teksRestart.setFillColor(sf::Color::White);
    sf::FloatRect tb = teksRestart.getLocalBounds();
    teksRestart.setOrigin({tb.position.x + tb.size.x/2.f, tb.position.y + tb.size.y/2.f});
    teksRestart.setPosition({960.f, 680.f});
    const sf::FloatRect kotakTombolRestart = tombolRestart.getGlobalBounds();

    EfekSuara sfx;
    const bool adaAudio = sfx.muat(
        "assets/sfx_billiard/bola_hit3.wav",
        "assets/sfx_billiard/bola_tabrak2.wav",
        "assets/sfx_billiard/bola_masuk.wav"
    );

    while (Jendela.isOpen()) {
        sf::Vector2i posisiPixelMouse = sf::Mouse::getPosition(Jendela);
        sf::Vector2f posisiDuniaMouse = Jendela.mapPixelToCoords(posisiPixelMouse);

        if (wasit.getState() == GameState::Aiming && !sedangPause) {
            stick.setaktif(true);
            stick.ArahkankeMouse(posisiDuniaMouse);
        }
        if (wasit.isBallInHand()) {
            stick.setaktif(false);
            if (!sedangPause) {
                daftarBola[0].setposisi(jepitKeKain(posisiDuniaMouse, wasit.isPlacementBehindLine()));
                daftarBola[0].setKecepatan({0.f, 0.f});
            }
        }

        float deltatime = pewaktu.restart().asSeconds();
        while (const std::optional<sf::Event> Kejadian = Jendela.pollEvent()) {
            if (Kejadian->is<sf::Event::Closed>()) {
                Jendela.close();
            } else if (Kejadian->is<sf::Event::Resized>()) {
                aturLetterbox(Jendela);
            } else if (const auto* Tombol = Kejadian->getIf<sf::Event::KeyPressed>()) {
                if (Tombol->code == sf::Keyboard::Key::F11) {
                    ubahFullscreen(Jendela, sedangFullscreen);
                }
            } else if (const auto* Tekan = Kejadian->getIf<sf::Event::MouseButtonPressed>()) {
                if (Tekan->button == sf::Mouse::Button::Left) {
                    const sf::Vector2f posisiKlik = Jendela.mapPixelToCoords(Tekan->position);
                    if (kotakIkonPause.contains(posisiKlik)) {
                        sedangPause = !sedangPause;
                    } 
                    else if ((wasit.getState() == GameState::GameOver || sedangPause) &&
                             kotakTombolRestart.contains(posisiKlik)) {
                        
                        wasit = GameLogic(lubangBilliard, titikAwalPutih, titikApex);
                        totalDetikBerjalan = 0.f;
                        sedangPause = false;
                        susunBola(daftarBola, &mejaBilliard, titikAwalPutih, titikApex, ptrBola, -1.f);
                        
                        std::cout << "[SYSTEM] Pertandingan di-restart!\n";
                    }
                    else if (!sedangPause && wasit.isBallInHand()) {
                        if (wasit.placeCueBall(daftarBola, mejaBilliard, jepitKeKain(posisiKlik, wasit.isPlacementBehindLine()))) {
                            std::cout << "[BALL-IN-HAND] Player " << wasit.getCurrentPlayer() << " menaruh bola putih.\n";
                        }
                    }
                    else if (!sedangPause && wasit.getState() == GameState::Aiming) {
                        stick.mulaiTarik();
                    }
                }
            } else if (const auto* Lepas = Kejadian->getIf<sf::Event::MouseButtonReleased>()) {
                if (Lepas->button == sf::Mouse::Button::Left && !sedangPause && wasit.getState() == GameState::Aiming) {
                    sf::Vector2f dorongan = stick.lepas_tembak();
                    if (dorongan.x != 0.f || dorongan.y != 0.f) {
                        daftarBola[0].pukul(dorongan);
                        wasit.onShotTaken(daftarBola);
                        if (adaAudio && sfx.pukul) {
                            sfx.pukul->play();
                        }
                    }
                }
            }
        }

        if (!sedangPause) {
            wasit.update(daftarBola, deltatime);
            stick.update(deltatime);
            totalDetikBerjalan += deltatime;
        }

        if (wasit.getState() != stateSebelumnya) {
            const GameState stateLama = stateSebelumnya;
            stateSebelumnya = wasit.getState();
            if (stateSebelumnya == GameState::PlacingCue) {
                std::cout << "[FOUL!] " << wasit.getFoulReason() << " -> Player " << wasit.getCurrentPlayer()
                          << " memegang bola putih (ball-in-hand)\n";
            } else if (stateSebelumnya == GameState::Aiming) {
                if (wasit.wasFoul() && stateLama != GameState::PlacingCue) std::cout << "[FOUL!] " << wasit.getFoulReason() << "\n";
                std::cout << "Giliran Player " << wasit.getCurrentPlayer() << " | "
                          << (wasit.isTableOpen() ? "Meja terbuka"
                              : (wasit.getGrupPemain(wasit.getCurrentPlayer()) == GrupBola::Polos
                                     ? "Grup: Polos (1-7)" : "Grup: Stripes (9-15)"))
                          << " | Skor P1: " << wasit.getScore(1)
                          << " - P2: " << wasit.getScore(2) << "\n";
            } else if (stateSebelumnya == GameState::GameOver) {
                std::cout << "=== GAME OVER === Pemenang: Player " << wasit.getWinner()
                          << " | " << wasit.getGameOverReason()
                          << " (Skor P1: " << wasit.getScore(1)
                          << " - P2: " << wasit.getScore(2) << ")\n";
            }
        }

        // Fisika bola (gerak, tabrakan, lubang) hanya dijalankan oleh wasit.update() di atas,
        // dan hanya saat tidak pause. Jangan update bola lagi di sini: bola jadi bergerak
        // dua kali per frame dan sentuhan pertama/rel yang dicatat wasit bisa terlewat.
        const bool adaTabrakanBola = wasit.consumeBallCollision();
        const int  bolaMasuk       = wasit.consumePocketedCount();

        if (adaTabrakanBola && adaAudio && sfx.pantul) {
            sfx.pantul->play();
        }
        if (bolaMasuk > 0 && adaAudio && sfx.masuk) {
            sfx.masuk->play();
        }

        Jendela.clear(sf::Color(30, 30, 30));
        if (latar) Jendela.draw(*latar);
        mejaBilliard.kirim_ke_jendela(Jendela);

        if (!adaMeja) {
            for (size_t i = 0; i < lubangBilliard.size(); ++i) {
                lubangBilliard[i].kirim_ke_jendela(Jendela);
            }
        }
        
        if (wasit.isPlacementBehindLine()) Jendela.draw(zonaBelakangGaris);   // area yang boleh dipakai (foul saat break)

        // ============================================================
        // PERBAIKAN: Hanya gambar bola yang masih aktif (isAktif == true)
        // ============================================================
        for (size_t i = 0; i < daftarBola.size(); ++i) {
            if (daftarBola[i].isAktif()) { 
                daftarBola[i].kirim_ke_jendela(Jendela);
            }
        }
        // ============================================================

        if (wasit.isBallInHand()) {
            const Koordinat posBola = daftarBola[0].getposisi();
            const bool valid = wasit.isCuePlacementValid(daftarBola, mejaBilliard, posBola);
            daftarBola[0].kirim_ke_jendela(Jendela);   // bola putih di atas bola lain agar posisi tidak valid terlihat jelas
            cincinPenempatan.setPosition(daftarBola[0].getPosisiSFML());
            cincinPenempatan.setOutlineColor(valid ? sf::Color(90, 255, 120, 230) : sf::Color(255, 80, 80, 230));
            Jendela.draw(cincinPenempatan);
        }

        stick.kirim_ke_jendela(Jendela);

        if (wasit.getState() == GameState::Aiming && !sedangPause) {
            sf::Vector2f posisiBolaPutih = daftarBola[0].getPosisiSFML();
            sf::Vector2f arahBidik = posisiDuniaMouse - posisiBolaPutih;
            float panjangArah = std::sqrt(arahBidik.x * arahBidik.x + arahBidik.y * arahBidik.y);
            if (panjangArah > 1.f) {
                sf::Vector2f arahSatuan = arahBidik / panjangArah;
                const float PANJANG_GARIS_BANTU = 1200.f;
                const PrediksiBidik prediksi = hitungPrediksiBidik(daftarBola, mejaBilliard, arahSatuan);

                if (prediksi.kenaBola) {
                    // Garis bidik berhenti di titik tumbukan (bola hantu), lalu tampilkan arah kedua bola.
                    garisBantu[0].position = posisiBolaPutih;
                    garisBantu[0].color    = sf::Color(255, 255, 255, 200);
                    garisBantu[1].position = prediksi.titikHantu;
                    garisBantu[1].color    = sf::Color(255, 255, 255, 200);
                    Jendela.draw(garisBantu);

                    bolaHantu.setPosition(prediksi.titikHantu);
                    Jendela.draw(bolaHantu);

                    // Panjang garis mengikuti tenaga yang diterima: tembakan tebal = target jauh, putih berhenti.
                    const float panjangTarget = 60.f + 220.f * prediksi.kekuatanTarget;
                    gambarGarisTebal(Jendela,
                                     prediksi.posisiTarget + prediksi.arahTarget * RADIUS_BOLA,
                                     prediksi.posisiTarget + prediksi.arahTarget * (RADIUS_BOLA + panjangTarget),
                                     4.f, sf::Color(255, 215, 0, 255), sf::Color(255, 215, 0, 70));

                    if (prediksi.kekuatanPutih > 0.02f) {
                        const float panjangPutih = 40.f + 160.f * prediksi.kekuatanPutih;
                        gambarGarisTebal(Jendela,
                                         prediksi.titikHantu + prediksi.arahPutih * RADIUS_BOLA,
                                         prediksi.titikHantu + prediksi.arahPutih * (RADIUS_BOLA + panjangPutih),
                                         3.f, sf::Color(90, 200, 255, 255), sf::Color(90, 200, 255, 70));
                    }
                } else {
                    garisBantu[0].position = posisiBolaPutih;
                    garisBantu[0].color    = sf::Color(255, 255, 255, 180);
                    garisBantu[1].position = posisiBolaPutih + arahSatuan * PANJANG_GARIS_BANTU;
                    garisBantu[1].color    = sf::Color(255, 255, 255, 0);
                    Jendela.draw(garisBantu);
                }
            }
        }

        Jendela.draw(panelGiliran);
        Jendela.draw(panelSkor);
        Jendela.draw(panelWaktu);
        Jendela.draw(panelPause);
        Jendela.draw(batangPauseKiri);
        Jendela.draw(batangPauseKanan);

        std::string statusGiliran;
        sf::Color warnaGiliran;
        if (wasit.getState() == GameState::GameOver) {
            statusGiliran = "GAME OVER - PEMENANG PLAYER " + std::to_string(wasit.getWinner());
            warnaGiliran  = sf::Color(255, 215, 0);
        } else {
            statusGiliran = "GILIRAN: PLAYER " + std::to_string(wasit.getCurrentPlayer());
            warnaGiliran  = (wasit.getCurrentPlayer() == 1) ? sf::Color(90, 190, 255) : sf::Color(255, 150, 60);
        }
        teksGiliran.setString(statusGiliran);
        teksGiliran.setFillColor(warnaGiliran);
        Jendela.draw(teksGiliran);

        int skorSolid = wasit.getJumlahMasuk(GrupBola::Polos);
        int skorStripe = wasit.getJumlahMasuk(GrupBola::Stripes);
        std::string pemainSolid = "-", pemainStripe = "-";
        for (int p = 1; p <= 2; ++p) {
            GrupBola grupPemainIni = wasit.getGrupPemain(p);
            if (grupPemainIni == GrupBola::Polos) {
                pemainSolid = "P" + std::to_string(p);
            } else if (grupPemainIni == GrupBola::Stripes) {
                pemainStripe = "P" + std::to_string(p);
            }
        }
        teksSkor.setString("SOLIDS  (" + pemainSolid  + ")  " + std::to_string(skorSolid)  + "/7\n"
                            "STRIPES (" + pemainStripe + ")  " + std::to_string(skorStripe) + "/7");
        Jendela.draw(teksSkor);

        teksWaktu.setString("Waktu: " + formatWaktu(totalDetikBerjalan));
        Jendela.draw(teksWaktu);

        if (wasit.isBallInHand()) {
            teksInfo.setString("FOUL: " + wasit.getFoulReason() + "  |  Player " + std::to_string(wasit.getCurrentPlayer()) +
                               (wasit.isPlacementBehindLine()
                                   ? ": letakkan bola putih di belakang garis (klik kiri)"
                                   : ": letakkan bola putih di mana saja (klik kiri)"));
            panelInfo.setSize({teksInfo.getLocalBounds().size.x + 28.f, 42.f});
            Jendela.draw(panelInfo);
            Jendela.draw(teksInfo);
        }

        if (sedangPause) {
            Jendela.draw(overlayPause);
            Jendela.draw(teksPause);
        }

        if (wasit.getState() == GameState::GameOver || sedangPause) {
            Jendela.draw(tombolRestart);
            Jendela.draw(teksRestart);
        }

        Jendela.display();
    }

    return 0;
}

// blm intgrasi 
int oldmain(){
    Game game;
    game.Run();
    return 0;
}