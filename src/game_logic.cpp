#include "game_logic.hpp"
#include <algorithm>
#include <cmath>

GameLogic::GameLogic(const std::vector<Lubang>& pockets, Koordinat cueStartPos, Koordinat footSpot)
    : pockets_(pockets), cueStartPos_(cueStartPos), footSpot_(footSpot) {}

GrupBola GameLogic::grupDariNomor(int nomor) {
    if (nomor >= 1 && nomor <= 7)  return GrupBola::Polos;
    if (nomor >= 9 && nomor <= 15) return GrupBola::Stripes;
    return GrupBola::Belum;
}

int GameLogic::getScore(int player) const {
    GrupBola g = grup_[player - 1];
    if (g == GrupBola::Belum) return 0;
    return pocketedByGroup_[g == GrupBola::Polos ? 0 : 1];
}

void GameLogic::onShotTaken(const std::vector<Bola>& balls) {
    if (state_ != GameState::Aiming) return;
    state_ = GameState::BallsMoving;

    pocketedOrder_.clear();
    cuePocketedThisTurn_ = false;
    firstContact_ = -1;
    railAfterContact_ = false;
    railBallsMask_ = 0;
    lastFoul_ = false;
    foulReason_.clear();

    // Catat apakah penembak sudah menghabiskan grupnya (berarti sasarannya bola 8).
    shooterOnEight_ = false;
    GrupBola g = grup_[currentPlayer_ - 1];
    if (g != GrupBola::Belum) {
        int sisa = 0;
        for (size_t i = 0; i < balls.size(); ++i) {
            if (balls[i].isAktif() && grupDariNomor(balls[i].getNomor()) == g) ++sisa;
        }
        shooterOnEight_ = (sisa == 0);
    }
}

void GameLogic::update(std::vector<Bola>& balls, float dt) {
    if (state_ != GameState::BallsMoving) return;

    // Sub-step: satu frame dipecah jadi beberapa langkah kecil. Dengan langkah besar (bola bergerak sampai
    // ~25 px per frame pada tenaga penuh), tumbukan baru terdeteksi setelah kedua bola saling menembus dalam,
    // sehingga arah pantulan (garis pusat kedua bola) meleset beberapa derajat dari yang seharusnya dan
    // garis prediksi bidik jadi tidak cocok. Batas jarak per langkah dibuat kecil agar hasilnya mendekati ideal.
    const float JARAK_MAKS_LANGKAH = 2.f;   // px
    const int   LANGKAH_MAKS       = 64;    // pengaman bila dt sangat besar (frame tersendat)
    float lajuMaks = 0.f;
    for (size_t i = 0; i < balls.size(); ++i) {
        if (!balls[i].isAktif()) continue;
        sf::Vector2f v = balls[i].getkecepatan();
        lajuMaks = std::max(lajuMaks, std::sqrt(v.x * v.x + v.y * v.y));
    }
    int langkah = static_cast<int>(std::ceil(lajuMaks * dt / JARAK_MAKS_LANGKAH));
    langkah = std::max(1, std::min(langkah, LANGKAH_MAKS));
    const float dtLangkah = dt / static_cast<float>(langkah);

    for (int s = 0; s < langkah; ++s) {
        for (size_t i = 0; i < balls.size(); ++i) {
            balls[i].update(dtLangkah);
        }

        for (size_t i = 0; i < balls.size(); ++i) {
            for (size_t j = i + 1; j < balls.size(); ++j) {
                if (balls[i].cekTabrakanBola(balls[j])) {
                    ballCollisionFlag_ = true;
                    // Sentuhan pertama bola putih = bola sasaran yang pertama kali ditabrak
                    if (firstContact_ == -1) {
                        if (balls[i].getNomor() == 0)      firstContact_ = balls[j].getNomor();
                        else if (balls[j].getNomor() == 0) firstContact_ = balls[i].getNomor();
                    }
                }
            }
        }

        // Rel: hanya dihitung setelah bola putih menyentuh bola sasaran
        for (size_t i = 0; i < balls.size(); ++i) {
            if (!balls[i].ambilDanResetRel()) continue;
            int n = balls[i].getNomor();
            if (n != 0) railBallsMask_ |= (1 << n);
            if (firstContact_ != -1) railAfterContact_ = true;
        }

        checkPockets(balls);
    }

    if (allBallsStopped(balls)) {
        endTurn(balls);
    }
}

void GameLogic::checkPockets(std::vector<Bola>& balls) {
    for (size_t i = 0; i < balls.size(); ++i) {
        if (!balls[i].isAktif()) continue;

        bool masuk = false;
        size_t lubangMasuk = 0;
        for (size_t j = 0; j < pockets_.size(); ++j) {
            if (pockets_[j].Apakah_bola_masuk(balls[i])) {
                masuk = true;
                lubangMasuk = j;
                break;
            }
        }

        if (!masuk) continue;

        balls[i].setStatus(false);
        ++pocketedCountFlag_;
        balls[i].setKecepatan({0.f, 0.f});

        int n = balls[i].getNomor();

        // Log bola masuk (tambahan Ezra, dipindah ke sini agar tidak menghitung skor dua kali)
        std::cout << "Bola " << n << " masuk! (Ke lubang: "
                  << pockets_[lubangMasuk].getPosisiLubang() << ")" << std::endl;

        if (n == 0) {
            cuePocketedThisTurn_ = true;
        } else {
            pocketedOrder_.push_back(n);
            GrupBola g = grupDariNomor(n);
            if (g != GrupBola::Belum) ++pocketedByGroup_[g == GrupBola::Polos ? 0 : 1];
        }
    }
}

bool GameLogic::allBallsStopped(const std::vector<Bola>& balls) {
    for (size_t i = 0; i < balls.size(); ++i) {
        if (!balls[i].isAktif()) continue;
        if (balls[i].sedangBergerak()) return false;
    }
    return true;
}

bool GameLogic::firstContactLegal(int nomor) const {
    if (isTableOpen()) return nomor != 8;     // meja terbuka: boleh bola mana pun kecuali 8
    if (shooterOnEight_) return nomor == 8;   // grup habis: wajib bola 8
    return nomor != 8 && grupDariNomor(nomor) == grup_[currentPlayer_ - 1];
}

void GameLogic::respotBola8(std::vector<Bola>& balls) {
    for (size_t i = 0; i < balls.size(); ++i) {
        if (balls[i].getNomor() != 8) continue;

        // Geser dari foot spot menjauhi bola putih (ke arah rel foot) sampai tidak menimpa bola lain
        const float arahGeser = (footSpot_.x < cueStartPos_.x) ? -1.f : 1.f;
        Koordinat pos = footSpot_;
        for (int coba = 0; coba < 12; ++coba) {
            bool bentrok = false;
            for (size_t k = 0; k < balls.size(); ++k) {
                if (k == i || !balls[k].isAktif()) continue;
                float dx = balls[k].getposisi().x - pos.x;
                float dy = balls[k].getposisi().y - pos.y;
                if (dx * dx + dy * dy < 41.f * 41.f) { bentrok = true; break; }
            }
            if (!bentrok) break;
            pos.x += arahGeser * 41.f;
        }
        balls[i].setStatus(true);
        balls[i].setposisi(pos);
        balls[i].setKecepatan({0.f, 0.f});
        balls[i].update(0.f);   // sinkronkan posisi visual
    }
}

void GameLogic::endTurn(std::vector<Bola>& balls) {
    const int penembak = currentPlayer_;
    const int lawan = (penembak == 1) ? 2 : 1;
    const bool tembakanBreak = breakPending_;
    breakPending_ = false;

    bool bola8Masuk = false;
    bool bolaLainMasuk = false;   // selain bola putih dan bola 8
    for (size_t i = 0; i < pocketedOrder_.size(); ++i) {
        if (pocketedOrder_[i] == 8) bola8Masuk = true;
        else bolaLainMasuk = true;
    }

    // ---- Deteksi foul ----
    bool foul = false;
    std::string alasan;
    auto tandaiFoul = [&](const char* a) { if (!foul) { foul = true; alasan = a; } };

    if (cuePocketedThisTurn_) tandaiFoul("Bola putih masuk lubang");

    if (firstContact_ == -1) {
        tandaiFoul("Bola putih tidak menyentuh bola apa pun");
    } else {
        if (!firstContactLegal(firstContact_)) {
            if (shooterOnEight_)         tandaiFoul("Harus menyentuh bola 8 lebih dulu");
            else if (firstContact_ == 8) tandaiFoul("Menyentuh bola 8 lebih dulu");
            else                         tandaiFoul("Menyentuh bola lawan lebih dulu");
        }

        if (tembakanBreak) {
            int jumlahRel = 0;
            for (int n = 1; n <= 15; ++n) if (railBallsMask_ & (1 << n)) ++jumlahRel;
            if (pocketedOrder_.empty() && jumlahRel < 4)
                tandaiFoul("Break tidak sah (kurang dari 4 bola menyentuh rel)");
        } else if (pocketedOrder_.empty() && !railAfterContact_) {
            tandaiFoul("Tidak ada bola yang menyentuh rel setelah tumbukan");
        }
    }

    // ---- Bola 8 masuk ----
    if (bola8Masuk) {
        if (tembakanBreak) {
            respotBola8(balls);          // masuk saat break: bola 8 ditaruh kembali, permainan lanjut
            bola8Masuk = false;
        } else {
            bool kalah = foul || !shooterOnEight_;
            state_ = GameState::GameOver;
            winner_ = kalah ? lawan : penembak;
            if (!kalah)       gameOverReason_ = "Memasukkan bola 8 secara sah";
            else if (foul)    gameOverReason_ = "Bola 8 masuk saat foul (" + alasan + ")";
            else              gameOverReason_ = "Bola 8 masuk sebelum semua bola grupnya habis";
            lastFoul_ = foul;
            foulReason_ = alasan;
            return;
        }
    }

    // ---- Penentuan grup (meja terbuka, bukan break, tidak foul) ----
    if (!foul && isTableOpen() && !tembakanBreak) {
        for (size_t i = 0; i < pocketedOrder_.size(); ++i) {
            GrupBola g = grupDariNomor(pocketedOrder_[i]);
            if (g == GrupBola::Belum) continue;
            grup_[penembak - 1] = g;
            grup_[lawan - 1] = (g == GrupBola::Polos) ? GrupBola::Stripes : GrupBola::Polos;
            break;
        }
    }

    // ---- Giliran berikutnya ----
    bool lanjut = false;
    if (!foul) {
        if (tembakanBreak) {
            lanjut = bolaLainMasuk;
        } else {
            for (size_t i = 0; i < pocketedOrder_.size(); ++i) {
                int n = pocketedOrder_[i];
                if (n != 8 && grupDariNomor(n) == grup_[penembak - 1]) { lanjut = true; break; }
            }
        }
    }

    lastFoul_ = foul;
    foulReason_ = alasan;
    if (foul || !lanjut) switchPlayer();

    if (foul) {
        // Ball-in-hand: pemain berikutnya menaruh bola putih sendiri. Kalau bola putih masuk lubang, aktifkan lagi
        // di titik awal sebagai posisi sementara (langsung dipindah pemain).
        for (size_t i = 0; i < balls.size(); ++i) {
            if (balls[i].getNomor() == 0 && !balls[i].isAktif()) {
                balls[i].setStatus(true);
                balls[i].setposisi(cueStartPos_);
                balls[i].setKecepatan({0.f, 0.f});
                balls[i].update(0.f);
            }
        }
        placementBehindLine_ = tembakanBreak;
        state_ = GameState::PlacingCue;
    } else {
        state_ = GameState::Aiming;
    }
}

bool GameLogic::isCuePlacementValid(const std::vector<Bola>& balls, const Meja& meja, Koordinat pos) const {
    const Bola* putih = nullptr;
    for (size_t i = 0; i < balls.size(); ++i) {
        if (balls[i].getNomor() == 0) { putih = &balls[i]; break; }
    }
    if (putih == nullptr) return false;
    const float R = putih->getRadius();

    // Pusat bola putih harus di atas kain (tidak menembus bantalan atau masuk area lubang).
    if (pos.x < meja.getbataskiri() + R || pos.x > meja.getbataskanan() - R) return false;
    if (pos.y < meja.getbatasatas()  + R || pos.y > meja.getbatasbawah() - R) return false;

    // Foul saat break: hanya di belakang head string (sisi kepala meja = sisi titik awal bola putih; di garis boleh).
    if (state_ == GameState::PlacingCue && placementBehindLine_) {
        const float arah = (cueStartPos_.x >= footSpot_.x) ? 1.f : -1.f;
        if ((pos.x - cueStartPos_.x) * arah < 0.f) return false;
    }

    // Tidak boleh menumpuk bola lain.
    for (size_t i = 0; i < balls.size(); ++i) {
        const Bola& b = balls[i];
        if (&b == putih || !b.isAktif()) continue;
        const float dx = b.getposisi().x - pos.x;
        const float dy = b.getposisi().y - pos.y;
        const float minJarak = R + b.getRadius() + 0.5f;
        if (dx * dx + dy * dy < minJarak * minJarak) return false;
    }
    return true;
}

bool GameLogic::placeCueBall(std::vector<Bola>& balls, const Meja& meja, Koordinat pos) {
    if (state_ != GameState::PlacingCue) return false;
    if (!isCuePlacementValid(balls, meja, pos)) return false;
    for (size_t i = 0; i < balls.size(); ++i) {
        if (balls[i].getNomor() != 0) continue;
        balls[i].setStatus(true);
        balls[i].setposisi(pos);
        balls[i].setKecepatan({0.f, 0.f});
        balls[i].update(0.f);
    }
    placementBehindLine_ = false;
    state_ = GameState::Aiming;
    return true;
}

void GameLogic::switchPlayer() {
    currentPlayer_ = (currentPlayer_ == 1) ? 2 : 1;
}