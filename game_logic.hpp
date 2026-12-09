#include "game_logic.H"
#include <cmath>
#include <algorithm>

GameLogic::GameLogic(const std::vector<Lubang>& pockets, Koordinat cueStartPos, Koordinat footSpot)
    : pockets_(pockets), cueStartPos_(cueStartPos), footSpot_(footSpot) {}

void GameLogic::onShotTaken(const std::vector<Bola>& balls) {
    state_ = GameState::BallsMoving;
    lastFoul_ = false;
    foulReason_ = "";
    pocketedOrder_.clear();
    cuePocketedThisTurn_ = false;
    firstContact_ = -1;
    railAfterContact_ = false;
    railBallsMask_ = 0;
    
    // Cek apakah pemain sudah harus memasukkan bola 8 (semua bola grupnya sudah habis)
    int grupIndex = (grup_[currentPlayer_ - 1] == GrupBola::Polos) ? 0 : 1;
    shooterOnEight_ = (pocketedByGroup_[grupIndex] >= 7);
}

void GameLogic::update(std::vector<Bola>& balls, float dt) {
    if (state_ == GameState::BallsMoving) {
        // 1. Cek bola yang masuk lubang SELAMA bola bergerak
        checkPockets(balls);

        // 2. Jika semua bola sudah berhenti, evaluasi akhir giliran (tambah skor, ganti giliran, dll)
        if (allBallsStopped(balls)) {
            endTurn(balls);
        }
    }
}

void GameLogic::checkPockets(std::vector<Bola>& balls) {
    for (auto& bola : balls) {
        if (!bola.isAktif()) continue; // Abaikan bola yang sudah masuk/tidak aktif

        for (const auto& pocket : pockets_) {
            // MENGGUNAKAN METHOD DARI Lubang.hpp ANDA
            if (pocket.Apakah_bola_masuk(bola)) { 
                int nomor = bola.getNomor();
                
                if (nomor == 0) {
                    cuePocketedThisTurn_ = true;
                    // Kembalikan bola putih ke posisi awal (sesuai permintaan mekanik Anda)
                    bola.setposisi(cueStartPos_);
                    bola.setKecepatan({0.f, 0.f}); // Hentikan gerakannya
                } else {
                    pocketedOrder_.push_back(nomor);
                    
                    // PENTING: Nonaktifkan bola agar tidak diproses fisika lagi & tidak tergambar
                    bola.setStatus(false); 
                    bola.setKecepatan({0.f, 0.f});
                    
                    // LANGSUNG TAMBAH PENGHITUNG SKOR BERDASARKAN GRUP
                    if (nomor >= 1 && nomor <= 7) {
                        pocketedByGroup_[0]++; // Polos
                    } else if (nomor >= 9 && nomor <= 15) {
                        pocketedByGroup_[1]++; // Stripes
                    }
                }
                break; // Bola sudah masuk, berhenti cek lubang lain untuk bola ini
            }
        }
    }
}

void GameLogic::endTurn(std::vector<Bola>& balls) {
    // 1. Evaluasi Foul
    if (cuePocketedThisTurn_) {
        lastFoul_ = true;
        foulReason_ = "Bola putih masuk lubang";
    } else if (!isTableOpen() && !firstContactLegal(firstContact_)) {
        lastFoul_ = true;
        foulReason_ = "Menyentuh bola lawan terlebih dahulu";
    }

    if (lastFoul_) {
        switchPlayer();
        breakPending_ = false;
        state_ = GameState::Aiming;
        return;
    }

    // 2. Evaluasi Bola yang Masuk (Tidak Foul)
    bool scoredThisTurn = false;
    GrupBola currentGroup = grup_[currentPlayer_ - 1];

    for (int nomor : pocketedOrder_) {
        if (nomor == 8) {
            // Logika Bola 8
            if (shooterOnEight_ && !lastFoul_) {
                winner_ = currentPlayer_;
                gameOverReason_ = "Memasukkan bola 8 secara legal";
                state_ = GameState::GameOver;
            } else {
                winner_ = (currentPlayer_ == 1) ? 2 : 1; // Lawan menang
                gameOverReason_ = "Memasukkan bola 8 terlalu awal atau saat foul";
                state_ = GameState::GameOver;
            }
            return; // Game Over, hentikan evaluasi
        }

        // Logika Bola Biasa (1-7, 9-15)
        GrupBola bolaGroup = grupDariNomor(nomor);
        
        if (isTableOpen()) {
            // Meja terbuka: Bola pertama yang masuk (bukan 8) menentukan grup pemain
            grup_[currentPlayer_ - 1] = bolaGroup;
            grup_[(currentPlayer_ == 1) ? 1 : 0] = (bolaGroup == GrupBola::Polos) ? GrupBola::Stripes : GrupBola::Polos;
            scoredThisTurn = true;
        } else {
            // Meja sudah tertutup
            if (bolaGroup == currentGroup) {
                scoredThisTurn = true; // Bola sendiri masuk, poin sudah tercatat di checkPockets
            }
            // Jika bola lawan yang masuk, scoredThisTurn tetap false (tidak dapat poin, giliran berganti)
        }
    }

    breakPending_ = false; // Tembakan break sudah selesai

    // 3. Tentukan Giliran Selanjutnya
    if (scoredThisTurn && !lastFoul_) {
        // Pemain berhasil memasukkan bola sendiri secara legal, lanjut giliran
        state_ = GameState::Aiming; 
        // currentPlayer_ TIDAK DIUBAH
    } else {
        // Tidak ada poin atau foul, ganti pemain
        switchPlayer();
        state_ = GameState::Aiming;
    }
}

void GameLogic::switchPlayer() {
    currentPlayer_ = (currentPlayer_ == 1) ? 2 : 1;
}

int GameLogic::getScore(int player) const {
    if (player < 1 || player > 2) return 0;
    GrupBola g = grup_[player - 1];
    if (g == GrupBola::Polos) return pocketedByGroup_[0];
    if (g == GrupBola::Stripes) return pocketedByGroup_[1];
    return 0; // Jika meja masih terbuka, skor tampilan adalah 0
}

GrupBola GameLogic::grupDariNomor(int nomor) {
    if (nomor >= 1 && nomor <= 7) return GrupBola::Polos;
    if (nomor >= 9 && nomor <= 15) return GrupBola::Stripes;
    return GrupBola::Belum; // Untuk bola 8 atau 0
}

// MENGGUNAKAN METHOD sedangBergerak() DARI Bola.hpp ANDA
bool GameLogic::allBallsStopped(const std::vector<Bola>& balls) {
    for (const auto& bola : balls) {
        if (bola.isAktif() && bola.sedangBergerak()) {
            return false; // Masih ada bola yang bergerak
        }
    }
    return true;
}

bool GameLogic::firstContactLegal(int nomor) const {
    if (isTableOpen()) return (nomor >= 1 && nomor <= 15); // Harus kena bola bernomor
    GrupBola currentGroup = grup_[currentPlayer_ - 1];
    GrupBola contactGroup = grupDariNomor(nomor);
    return (contactGroup == currentGroup || nomor == 8); // Harus kena bola sendiri, atau bola 8 jika sudah waktunya
}

void GameLogic::respotBola8(std::vector<Bola>& balls) {
    // Implementasi opsional jika bola 8 masuk saat break
}
