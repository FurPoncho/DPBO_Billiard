#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <not_our_h/Koordinat.hpp>
#include "not_our_h/Meja.hpp"
#include "not_our_h/cue.hpp"
#include "not_our_h/Bola.hpp"
#include "not_our_h/Lubang.hpp"


#include <iostream>

struct DataLubang 
{
    float x, y, rTangkap, rMulut; 
    const char* nama; 
};

class Manage_Ukur {
    private:
    std::vector<Lubang> lubangBilliard;

    std::unique_ptr<Koordinat> OFFSET_MEJA = std::make_unique<Koordinat>(50.f, 26.f); // posisi kiri atas meja billiard di window
    const float KAIN_KIRI = OFFSET_MEJA->x + 77.f;    // was 117, we make it 77 
    const float KAIN_ATAS = OFFSET_MEJA->y + 77.f;    
    const float KAIN_LEBAR  = 1586.f;
    const float KAIN_TINGGI = 794.f;

    const float GARIS_BREAK_X = OFFSET_MEJA->x + 1348.f;                  
    const float FOOT_SPOT_X   = KAIN_KIRI + 0.25f * KAIN_LEBAR;         
    const float TENGAH_Y      = KAIN_ATAS + KAIN_TINGGI / 2.f;   

    const Koordinat titikAwalPutih = Koordinat(this->GARIS_BREAK_X, this->TENGAH_Y);
    Koordinat titikApex = Koordinat(FOOT_SPOT_X, TENGAH_Y);

    std::shared_ptr<Meja> mejaBilliard = std::make_shared<Meja>(Koordinat(KAIN_KIRI, KAIN_ATAS), KAIN_TINGGI, KAIN_LEBAR, 40.f);

    public:
    Manage_Ukur ()
    {
    std::cout << "Man_Ukur aktif\n";
    }

    // untuk wasit
    std::vector<Lubang> get_UkuranLubang ();
    Koordinat get_CueStartPos ();
    Koordinat footSpot();

    // untuk bola
    void susunBola(std::vector<Bola>& daftarBola, const Meja* meja,
               Koordinat titikAwalPutih, Koordinat titikApex,
               const std::array<const sf::Texture*, 16>& tekstur, float arah);

    //untuk meja
    std::shared_ptr<Meja> makeMeja();

    //untuk cue
    std::shared_ptr<cue> makeCue(std::vector<Bola>& daftarBola);
    

};



std::vector<Lubang> Manage_Ukur::get_UkuranLubang ()
{
    const DataLubang DATA_LUBANG[6] = {
        { OFFSET_MEJA->x +   85.f, OFFSET_MEJA->y +  97.f, 44.f, 110.f, "Kiri Atas"    },
        { OFFSET_MEJA->x + 899.5f, OFFSET_MEJA->y +  74.f, 38.f, 100.f, "Tengah Atas"  },
        { OFFSET_MEJA->x + 1722.f, OFFSET_MEJA->y +  96.f, 44.f, 110.f, "Kanan Atas"   },
        { OFFSET_MEJA->x +   85.f, OFFSET_MEJA->y + 934.f, 44.f, 110.f, "Kiri Bawah"   },
        { OFFSET_MEJA->x + 899.5f, OFFSET_MEJA->y + 953.f, 38.f, 100.f, "Tengah Bawah" },
        { OFFSET_MEJA->x + 1722.f, OFFSET_MEJA->y + 934.f, 44.f, 110.f, "Kanan Bawah"  }
    };

    for (int i = 0; i < 6; ++i) {
        const DataLubang& d = DATA_LUBANG[i];
        lubangBilliard.emplace_back(Koordinat(d.x, d.y), d.rTangkap, sf::Color::Black, d.nama);
        mejaBilliard->tambahMulutLubang(Koordinat(d.x, d.y), d.rMulut);
    }
    return lubangBilliard;
}
Koordinat Manage_Ukur::get_CueStartPos ()
{
    return titikAwalPutih;
}
Koordinat Manage_Ukur::footSpot()
{
    return titikApex;
}

std::shared_ptr<Meja> Manage_Ukur::makeMeja()
{ 
    return std::make_shared<Meja>(Koordinat(KAIN_KIRI, KAIN_ATAS), KAIN_TINGGI, KAIN_LEBAR, 40.f); 
}
std::shared_ptr<cue> Manage_Ukur::makeCue(std::vector<Bola>& daftarBola)
{
    return std::make_shared<cue>(&daftarBola[0], 480.f, 9.f);
}


// i know this should be here instead, but no time to implement this measure anymore. just get the game running first. -pon

// void susunBola(std::vector<Bola>& daftarBola, const Meja* meja,
//                Koordinat titikAwalPutih, Koordinat titikApex,
//                const std::array<const sf::Texture*, 16>& tekstur, float arah) {
//     daftarBola.reserve(16);
//     daftarBola.clear();

//     daftarBola.emplace_back(titikAwalPutih, RADIUS_BOLA, sf::Color::White,
//                             namaBola(0), 0, meja, tekstur[0]);

//     const float jarakKolom = std::sqrt(3.f) * RADIUS_BOLA;
//     const float jarakBola  = 2.f * RADIUS_BOLA + 0.5f;

//     for (int kolom = 0; kolom < 5; ++kolom) {
//         const int jumlah = kolom + 1;
//         for (int k = 0; k < jumlah; ++k) {
//             const int nomor = FORMASI[kolom][k];
//             const float x = titikApex.x + arah * kolom * (jarakKolom + 0.5f);
//             const float y = titikApex.y + (k - kolom / 2.f) * jarakBola;
//             daftarBola.emplace_back(Koordinat(x, y), RADIUS_BOLA, warnaBola(nomor),
//                                     namaBola(nomor), nomor, meja, tekstur[nomor]);
//         }
//     }
// }
