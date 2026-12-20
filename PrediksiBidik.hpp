#pragma once
#include <SFML/System.hpp>
#include <cmath>
#include <vector>
#include "Bola.hpp"
#include "Meja.hpp"

// Prediksi tembakan untuk garis bantu (tanpa menggambar apa pun, murni hitungan).
//
// Dasar: tumbukan di Bola::cekTabrakanBola. Dua bola bermassa sama, komponen kecepatan searah garis
// pusat (normal) saling bertukar (dikali elastisitas 0.98), komponen tegak lurusnya (tangensial) tetap.
// Karena bola target awalnya diam, akibatnya:
//   - bola target bergerak searah garis pusat saat kontak (dari titik hantu ke pusat target),
//   - bola putih meluncur tegak lurus arah itu (aturan 90 derajat); kalau tembakan lurus, bola putih berhenti.
// "Titik hantu" = posisi pusat bola putih tepat saat menyentuh target.
struct PrediksiBidik {
    bool kenaBola = false;            // true kalau garis bidik mengenai sebuah bola sebelum menyentuh rel
    int  nomorTarget = -1;
    sf::Vector2f titikHantu{};        // pusat bola putih saat kontak
    sf::Vector2f posisiTarget{};      // pusat bola target
    sf::Vector2f arahTarget{};        // vektor satuan arah bola target setelah tumbukan
    sf::Vector2f arahPutih{};         // vektor satuan arah bola putih setelah tumbukan ((0,0) bila tembakan lurus)
    float kekuatanTarget = 0.f;       // 0..1, bagian tenaga yang diterima target (cos sudut potong)
    float kekuatanPutih  = 0.f;       // 0..1, bagian tenaga yang tersisa pada bola putih (sin sudut potong)
};

// arahSatuan harus vektor satuan. Bola putih = bola bernomor 0.
inline PrediksiBidik hitungPrediksiBidik(const std::vector<Bola>& daftarBola, const Meja& meja,
                                         sf::Vector2f arahSatuan) {
    PrediksiBidik hasil;

    const Bola* putih = nullptr;
    for (size_t i = 0; i < daftarBola.size(); ++i) {
        if (daftarBola[i].getNomor() == 0) { putih = &daftarBola[i]; break; }
    }
    if (putih == nullptr || !putih->isAktif()) return hasil;

    const sf::Vector2f p = putih->getPosisiSFML();
    const float R = putih->getRadius();

    // Jarak (sepanjang arah bidik) sampai pusat bola putih menyentuh rel.
    float tRel = 1.0e9f;
    const float kiri = meja.getbataskiri() + R, kanan = meja.getbataskanan() - R;
    const float atas = meja.getbatasatas() + R, bawah = meja.getbatasbawah() - R;
    if (arahSatuan.x > 1e-6f)  tRel = std::min(tRel, (kanan - p.x) / arahSatuan.x);
    if (arahSatuan.x < -1e-6f) tRel = std::min(tRel, (kiri  - p.x) / arahSatuan.x);
    if (arahSatuan.y > 1e-6f)  tRel = std::min(tRel, (bawah - p.y) / arahSatuan.y);
    if (arahSatuan.y < -1e-6f) tRel = std::min(tRel, (atas  - p.y) / arahSatuan.y);

    // Bola pertama yang tersentuh: perpotongan garis bidik dengan lingkaran radius (R + R_target) di sekitar target.
    float tTerdekat = 1.0e9f;
    const Bola* target = nullptr;
    for (size_t i = 0; i < daftarBola.size(); ++i) {
        const Bola& b = daftarBola[i];
        if (&b == putih || !b.isAktif()) continue;
        const sf::Vector2f m = p - b.getPosisiSFML();
        const float jumlahRadius = R + b.getRadius();
        const float bb = m.x * arahSatuan.x + m.y * arahSatuan.y;
        const float cc = m.x * m.x + m.y * m.y - jumlahRadius * jumlahRadius;
        const float diskriminan = bb * bb - cc;
        if (diskriminan < 0.f) continue;
        const float t = -bb - std::sqrt(diskriminan);
        if (t < 0.f) continue;                      // di belakang bola putih (atau sudah menempel)
        if (t < tTerdekat) { tTerdekat = t; target = &b; }
    }

    // Kalau rel tersentuh lebih dulu, bola putih memantul dulu: tidak ada prediksi tumbukan (garis biasa).
    if (target == nullptr || tTerdekat > tRel) return hasil;

    hasil.kenaBola      = true;
    hasil.nomorTarget   = target->getNomor();
    hasil.titikHantu    = p + arahSatuan * tTerdekat;
    hasil.posisiTarget  = target->getPosisiSFML();

    sf::Vector2f n = hasil.posisiTarget - hasil.titikHantu;
    const float panjangN = std::sqrt(n.x * n.x + n.y * n.y);
    if (panjangN < 1e-4f) return hasil;
    n = n / panjangN;
    hasil.arahTarget = n;

    const float cosSudut = arahSatuan.x * n.x + arahSatuan.y * n.y;      // komponen searah garis pusat
    sf::Vector2f tangensial = arahSatuan - n * cosSudut;                 // komponen yang tetap pada bola putih
    const float sinSudut = std::sqrt(tangensial.x * tangensial.x + tangensial.y * tangensial.y);
    hasil.kekuatanTarget = std::max(0.f, cosSudut);
    hasil.kekuatanPutih  = sinSudut;
    if (sinSudut > 0.02f) hasil.arahPutih = tangensial / sinSudut;       // lurus (sin ~ 0): bola putih berhenti
    return hasil;
}
