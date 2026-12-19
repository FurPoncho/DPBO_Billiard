#pragma once
#include "Bentuk.hpp"
#include "Meja.hpp"
#include <string>
#include <cmath>
#include <algorithm>

class Bola : public Bentuk {
private:
    float radius;
    sf::Vector2f Kecepatan;
    std::string nama_bola;
    int nomor_bola;
    bool status_bola;
    sf::CircleShape wujud_bola;
    const Meja* meja_ref;
    bool menyentuhRel_ = false;  // di-set saat bola memantul di rel; dibaca GameLogic

public:
    Bola(Koordinat pos = Koordinat(), float r = 20.0f, sf::Color w = sf::Color::White,
         std::string nama = "Bola", int nomor = 0, const Meja* meja = nullptr, const sf::Texture* tekstur = nullptr)
        : Bentuk(pos, w), radius(r), nama_bola(nama), nomor_bola(nomor), status_bola(true),
          Kecepatan{0.f, 0.f}, meja_ref(meja)
    {
        wujud_bola.setRadius(radius);
        wujud_bola.setPointCount(64);   // lingkaran lebih halus untuk tekstur
        wujud_bola.setOrigin({radius, radius});
        wujud_bola.setPosition(getPosisiSFML());

        if (tekstur != nullptr) {
            wujud_bola.setTexture(tekstur);
            wujud_bola.setFillColor(sf::Color::White);
        } else {
            wujud_bola.setFillColor(Warna);
        }
    }

    void setTexture(const sf::Texture* tekstur) {
        if (tekstur != nullptr) {
            wujud_bola.setTexture(tekstur);
            wujud_bola.setFillColor(sf::Color::White);
        }
    }

    // Sinkronkan posisi visual SFML otomatis saat posisi diubah (misal respawn foul)
    void setposisi(Koordinat pos) {
        Posisi_dia = pos;
        wujud_bola.setPosition(getPosisiSFML());
    }

    void update(float deltatime) override {
        if (!status_bola) return;

        Posisi_dia.x += Kecepatan.x * deltatime;
        Posisi_dia.y += Kecepatan.y * deltatime;

        // Gesekan kain dinormalkan ke 60 FPS agar konsisten di semua refresh rate & sub-step
        float gesekan_kain = std::pow(0.992f, deltatime * 60.f);
        Kecepatan.x *= gesekan_kain;
        Kecepatan.y *= gesekan_kain;

        if (std::abs(Kecepatan.x) < 3.f && std::abs(Kecepatan.y) < 3.f) {
            Kecepatan = {0.f, 0.f};
        }

        if (meja_ref != nullptr) {
            float koefisien_pantul = -0.85f;

            // Jarak yang masih bisa ditempuh sebelum berhenti: v / k, dengan k = -60 * ln(0.992) per detik
            // (gesekan di atas), dikurangi ambang berhenti 3 px/s.
            const float lajuSkalar  = std::sqrt(Kecepatan.x * Kecepatan.x + Kecepatan.y * Kecepatan.y);
            const float jarakHenti  = std::max(0.f, lajuSkalar - 3.f) / 0.4817f;
            if (!meja_ref->dekatMulutLubang(Posisi_dia.x, Posisi_dia.y, Kecepatan.x, Kecepatan.y, jarakHenti)) {
                // Pantulan rel normal di luar mulut lubang
                if (Posisi_dia.x - radius <= meja_ref->getbataskiri()) {
                    Posisi_dia.x = meja_ref->getbataskiri() + radius;
                    if (Kecepatan.x < 0.f) { menyentuhRel_ = true; Kecepatan.x *= koefisien_pantul; }
                }
                else if (Posisi_dia.x + radius >= meja_ref->getbataskanan()) {
                    Posisi_dia.x = meja_ref->getbataskanan() - radius;
                    if (Kecepatan.x > 0.f) { menyentuhRel_ = true; Kecepatan.x *= koefisien_pantul; }
                }

                if (Posisi_dia.y - radius <= meja_ref->getbatasatas()) {
                    Posisi_dia.y = meja_ref->getbatasatas() + radius;
                    if (Kecepatan.y < 0.f) { menyentuhRel_ = true; Kecepatan.y *= koefisien_pantul; }
                }
                else if (Posisi_dia.y + radius >= meja_ref->getbatasbawah()) {
                    Posisi_dia.y = meja_ref->getbatasbawah() - radius;
                    if (Kecepatan.y > 0.f) { menyentuhRel_ = true; Kecepatan.y *= koefisien_pantul; }
                }
            } else {
                // Dinding pengaman di dalam leher lubang agar bola yang meleset tidak kabur keluar layar
                float batas_leher = radius * 2.2f;

                if (Posisi_dia.x < meja_ref->getbataskiri() - batas_leher) {
                    Posisi_dia.x = meja_ref->getbataskiri() - batas_leher;
                    if (Kecepatan.x < 0.f) Kecepatan.x *= koefisien_pantul;
                }
                else if (Posisi_dia.x > meja_ref->getbataskanan() + batas_leher) {
                    Posisi_dia.x = meja_ref->getbataskanan() + batas_leher;
                    if (Kecepatan.x > 0.f) Kecepatan.x *= koefisien_pantul;
                }

                if (Posisi_dia.y < meja_ref->getbatasatas() - batas_leher) {
                    Posisi_dia.y = meja_ref->getbatasatas() - batas_leher;
                    if (Kecepatan.y < 0.f) Kecepatan.y *= koefisien_pantul;
                }
                else if (Posisi_dia.y > meja_ref->getbatasbawah() + batas_leher) {
                    Posisi_dia.y = meja_ref->getbatasbawah() + batas_leher;
                    if (Kecepatan.y > 0.f) Kecepatan.y *= koefisien_pantul;
                }
            }
        }

        wujud_bola.setPosition(getPosisiSFML());

        // Efek menggelinding visual pada tekstur bola
        float kecepatanSkalar = std::sqrt(Kecepatan.x * Kecepatan.x + Kecepatan.y * Kecepatan.y);
        float kecepatanSudut  = kecepatanSkalar / radius;
        wujud_bola.rotate(sf::radians(kecepatanSudut * deltatime));
    }

    // Mengembalikan true kalau kedua bola benar-benar bertabrakan pada pemanggilan ini.
    bool cekTabrakanBola(Bola& bolaLain) {
        if (!this->status_bola || !bolaLain.status_bola || this == &bolaLain) {
            return false;
        }

        float dx = bolaLain.Posisi_dia.x - this->Posisi_dia.x;
        float dy = bolaLain.Posisi_dia.y - this->Posisi_dia.y;
        float jarakKuadrat = (dx * dx) + (dy * dy);
        float totalRadius = this->radius + bolaLain.radius;

        if (jarakKuadrat <= (totalRadius * totalRadius) && jarakKuadrat > 0.0001f) {
            float jarak = std::sqrt(jarakKuadrat);
            float nx = dx / jarak;
            float ny = dy / jarak;

            // 1. Pisahkan posisi bola yang tumpang tindih
            float overlap = 0.5f * (totalRadius - jarak);
            this->Posisi_dia.x -= nx * overlap;
            this->Posisi_dia.y -= ny * overlap;
            bolaLain.Posisi_dia.x += nx * overlap;
            bolaLain.Posisi_dia.y += ny * overlap;

            this->wujud_bola.setPosition(this->getPosisiSFML());
            bolaLain.wujud_bola.setPosition(bolaLain.getPosisiSFML());

            // 2. Proyeksi kecepatan ke sumbu normal & tangensial
            float tx = -ny;
            float ty = nx;

            float dpTan1 = this->Kecepatan.x * tx + this->Kecepatan.y * ty;
            float dpTan2 = bolaLain.Kecepatan.x * tx + bolaLain.Kecepatan.y * ty;

            float dpNorm1 = this->Kecepatan.x * nx + this->Kecepatan.y * ny;
            float dpNorm2 = bolaLain.Kecepatan.x * nx + bolaLain.Kecepatan.y * ny;

            // 3. Guard clause: jika bola sudah saling menjauh, jangan tukar kecepatan lagi
            if (dpNorm1 - dpNorm2 <= 0.f) {
                return false;
            }

            // 4. Tukar momentum normal dengan elastisitas bola billiard
            float elastisitas = 0.98f;
            float normBaru1 = dpNorm2 * elastisitas;
            float normBaru2 = dpNorm1 * elastisitas;

            this->Kecepatan.x = (tx * dpTan1) + (nx * normBaru1);
            this->Kecepatan.y = (ty * dpTan1) + (ny * normBaru1);

            bolaLain.Kecepatan.x = (tx * dpTan2) + (nx * normBaru2);
            bolaLain.Kecepatan.y = (ty * dpTan2) + (ny * normBaru2);

            return true;
        }
        return false;
    }

    void kirim_ke_jendela(sf::RenderWindow& Jendela) override {
        if (status_bola) {
            Jendela.draw(wujud_bola);
        }
    }

    void pukul(sf::Vector2f dorongan) { Kecepatan = dorongan; }
    sf::Vector2f getkecepatan() const { return Kecepatan; }
    void setKecepatan(sf::Vector2f v) { Kecepatan = v; }
    float getRadius() const { return radius; }
    bool isAktif() const { return status_bola; }
    void setStatus(bool status) { status_bola = status; }
    std::string getNama() const { return nama_bola; }
    int getNomor() const { return nomor_bola; }
    // Baca lalu hapus penanda "baru saja memantul di rel".
    bool ambilDanResetRel() { bool r = menyentuhRel_; menyentuhRel_ = false; return r; }
    bool sedangBergerak() const { return (Kecepatan.x != 0.f || Kecepatan.y != 0.f); }
};