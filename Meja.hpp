#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <optional>
#include <string>
#include <cmath>
#include <vector>
#include "Koordinat.hpp"
#include "Bentuk.hpp"
using std::cout;
using std::endl;



class Meja : public Bentuk {
    private:
    float panjang;
    float lebar;
    float tebal_dinding;
    sf::RectangleShape wujud_meja;
    // Tekstur meja (opsional). Kalau terpasang, sprite ini yang digambar, bukan persegi hijau.
    std::optional<sf::Sprite> sprite_;
    // Area "mulut" lubang: di dalam area ini dinding tidak memantulkan bola,
    // supaya bola bisa lewat ke lubang yang letaknya di luar tepi kain.
    struct MulutLubang { float x, y, r, rTangkap; };
    std::vector<MulutLubang> mulut_;
    public:
    Meja(Koordinat posisi_kiri_atas, float p, float l, float tb= 30.f ) : 
    Bentuk(posisi_kiri_atas, sf::Color(20, 108, 44)), panjang(p), lebar(l), tebal_dinding(tb) 
    {
        wujud_meja.setSize({lebar, panjang});
        wujud_meja.setFillColor(Warna);
        wujud_meja.setPosition(getPosisiSFML());
        wujud_meja.setOutlineThickness(tebal_dinding);
        wujud_meja.setOutlineColor(sf::Color(101, 55, 24));
    }
    void update(float deltatime) override {}
    void kirim_ke_jendela(sf::RenderWindow& Jendela) override {
        if (sprite_) Jendela.draw(*sprite_);
        else         Jendela.draw(wujud_meja);
    }
    // 'tekstur' harus tetap hidup selama Meja dipakai (sprite hanya menyimpan pointer).
    void pasangTekstur(const sf::Texture& tekstur, Koordinat posisiGambar) {
        sprite_.emplace(tekstur);
        sprite_->setPosition({posisiGambar.x, posisiGambar.y});
    }
    bool punyaTekstur() const { return sprite_.has_value(); }
    // radiusTangkap = radius lubang (bola dianggap masuk bila pusatnya sedekat ini). Kalau tidak diisi,
    // diperkirakan 40% dari radius mulut.
    void tambahMulutLubang(Koordinat pusat, float radius, float radiusTangkap = 0.f) {
        mulut_.push_back({pusat.x, pusat.y, radius, radiusTangkap > 0.f ? radiusTangkap : 0.4f * radius});
    }
    // True kalau titik (x,y) ada di mulut sebuah lubang DAN bergerak menuju lubang itu, yaitu:
    //  (a) sudut antara arah gerak dan arah ke pusat lubang <= ~45 derajat, ATAU
    //  (b) garis geraknya melewati pusat lubang dalam jarak <= radius tangkap DAN tenaganya cukup untuk sampai
    //      ke lubang (kalau tidak, bola akan berhenti menggantung di luar kain, jadi dinding tetap aktif).
    // Syarat (b) penting untuk tembakan di tepi lubang: makin dekat ke lubang, sudutnya makin besar
    // (>45 derajat) walau bola tetap akan masuk; tanpa (b) dinding aktif lagi sebelum bola sempat
    // masuk dan bola terpental. Bola yang hanya lewat atau menjauh tetap dipantulkan dinding.
    // jarakHenti = perkiraan jarak yang masih bisa ditempuh bola sebelum berhenti karena gesekan.
    bool dekatMulutLubang(float x, float y, float vx, float vy, float jarakHenti = 1.0e9f) const {
        const float kecepatan2 = vx * vx + vy * vy;
        for (size_t i = 0; i < mulut_.size(); ++i) {
            float dx = mulut_[i].x - x, dy = mulut_[i].y - y;      // arah ke pusat lubang
            float jarak2 = dx * dx + dy * dy;
            if (jarak2 > mulut_[i].r * mulut_[i].r) continue;
            if (kecepatan2 < 1.f) return true;                      // bola diam di mulut: jangan dipantulkan
            float dot = dx * vx + dy * vy;
            if (dot <= 0.f) continue;                              // menjauh dari lubang
            // (a) cos(sudut) >= 0.7  <=>  dot >= 0.7 * |d| * |v|
            if (dot * dot >= 0.49f * jarak2 * kecepatan2) return true;
            // (b) jarak tegak lurus pusat lubang ke garis gerak: |d x v| / |v|  <=  radius tangkap
            float silang = dx * vy - dy * vx;
            if (silang * silang <= mulut_[i].rTangkap * mulut_[i].rTangkap * kecepatan2 &&
                jarakHenti >= std::sqrt(jarak2) - mulut_[i].rTangkap) return true;
        }
        return false;
    }
    float getbataskiri() const{return Posisi_dia.x;}
    float getbataskanan() const{return Posisi_dia.x + lebar;}
    float getbatasatas() const{return Posisi_dia.y;}
    float getbatasbawah() const {return Posisi_dia.y + panjang;}
};