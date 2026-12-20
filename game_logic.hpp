#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Bola.hpp"
#include "Lubang.hpp"
#include "Koordinat.hpp"
#include "Meja.hpp"

enum class GameState {
    Aiming,
    BallsMoving,
    PlacingCue,   // ball-in-hand: setelah foul pemain berikutnya menaruh bola putih di mana saja di atas kain
    GameOver
};

// Grup bola pemain pada 8-Ball. "Belum" = meja masih terbuka (grup belum ditentukan).
enum class GrupBola {
    Belum,
    Polos,    // bola 1-7
    Stripes   // bola 9-15
};

class GameLogic {
public:
    // footSpot = titik apex segitiga; dipakai untuk menaruh ulang bola 8 jika masuk saat break.
    GameLogic(const std::vector<Lubang>& pockets, Koordinat cueStartPos, Koordinat footSpot);

    // Panggil tepat setelah bola putih dipukul (butuh daftar bola untuk mencatat kondisi awal tembakan).
    void onShotTaken(const std::vector<Bola>& balls);
    void update(std::vector<Bola>& balls, float dt);

    GameState getState() const { return state_; }

    // Ball-in-hand (aturan standar): setelah foul, pemain berikutnya boleh menaruh bola putih di mana saja
    // di atas kain, selama tidak menumpuk bola lain. Bola putih yang masuk lubang diaktifkan lagi di sini.
    bool isBallInHand() const { return state_ == GameState::PlacingCue; }
    // Foul pada tembakan break: bola putih hanya boleh ditaruh di belakang head string (garis di sisi titik awal
    // bola putih, x = cueStartPos), seperti aturan resmi. Foul di tembakan biasa: di mana saja di atas kain.
    bool isPlacementBehindLine() const { return state_ == GameState::PlacingCue && placementBehindLine_; }
    bool isCuePlacementValid(const std::vector<Bola>& balls, const Meja& meja, Koordinat pos) const;
    // Menaruh bola putih di pos lalu lanjut ke Aiming. Mengembalikan false (tidak mengubah apa pun) bila pos tidak valid.
    bool placeCueBall(std::vector<Bola>& balls, const Meja& meja, Koordinat pos);
    int  getCurrentPlayer() const { return currentPlayer_; }
    // Skor = jumlah bola grup pemain yang sudah masuk lubang (0 selama meja masih terbuka).
    int  getScore(int player) const;
    // Jumlah bola satu grup (Polos/Stripes) yang sudah masuk lubang, tetap terhitung walau meja masih terbuka.
    int  getJumlahMasuk(GrupBola g) const { return g == GrupBola::Belum ? 0 : pocketedByGroup_[g == GrupBola::Polos ? 0 : 1]; }
    int  getWinner() const { return winner_; }
    bool wasFoul() const { return lastFoul_; }
    const std::string& getFoulReason() const { return foulReason_; }
    const std::string& getGameOverReason() const { return gameOverReason_; }

    GrupBola getGrupPemain(int player) const { return grup_[player - 1]; }
    bool isTableOpen() const { return grup_[0] == GrupBola::Belum; }
    bool isBreakShot() const { return breakPending_; }

    // Penanda untuk efek suara di luar wasit: dibaca lalu direset (sekali per frame).
    // Wasit satu-satunya yang menjalankan fisika, jadi hanya dia yang tahu kapan terjadi tabrakan/bola masuk.
    bool consumeBallCollision() { bool r = ballCollisionFlag_; ballCollisionFlag_ = false; return r; }
    int  consumePocketedCount() { int r = pocketedCountFlag_; pocketedCountFlag_ = 0; return r; }

    static GrupBola grupDariNomor(int nomor);
    static bool allBallsStopped(const std::vector<Bola>& balls);

private:
    void checkPockets(std::vector<Bola>& balls);
    void endTurn(std::vector<Bola>& balls);
    void switchPlayer();
    bool firstContactLegal(int nomor) const;
    void respotBola8(std::vector<Bola>& balls);

    std::vector<Lubang> pockets_;
    Koordinat cueStartPos_;
    Koordinat footSpot_;

    GameState state_ = GameState::Aiming;
    int currentPlayer_ = 1;
    int winner_ = 0;
    std::string gameOverReason_;

    // Status aturan 8-Ball
    GrupBola grup_[2] = {GrupBola::Belum, GrupBola::Belum};
    int  pocketedByGroup_[2] = {0, 0};   // [0] polos, [1] stripes
    bool breakPending_ = true;           // true sampai tembakan pertama selesai

    // Catatan tembakan yang sedang berjalan
    std::vector<int> pocketedOrder_;     // nomor bola (bukan putih) sesuai urutan masuk
    bool cuePocketedThisTurn_ = false;
    int  firstContact_ = -1;             // nomor bola pertama yang disentuh bola putih
    bool railAfterContact_ = false;
    int  railBallsMask_ = 0;             // bit n = bola n menyentuh rel (untuk aturan break)
    bool shooterOnEight_ = false;        // grup penembak sudah habis saat tembakan dimulai

    bool lastFoul_ = false;
    std::string foulReason_;
    bool placementBehindLine_ = false;   // ball-in-hand setelah foul saat break

    // Penanda untuk efek suara (lihat consume*)
    bool ballCollisionFlag_ = false;
    int  pocketedCountFlag_ = 0;
};