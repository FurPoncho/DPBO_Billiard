#pragma once
#include <memory>
#include <vector>
#include <h/Context.hpp>
#include "h/man_measure.hpp"
#include "h/Extra.hpp"
#include "h/Layar_Pause.hpp"

#include <not_our_h/Meja.hpp>
#include <not_our_h/game_logic.hpp>
#include "not_our_h/Lubang.hpp"
#include "not_our_h/Koordinat.hpp"
#include "not_our_h/Cue.hpp"



#include <iostream>

class Layar_Bermain : public Layar {
    private:
    Manage_Ukur the_ukur;

    // turn into bool vector if bigger than 10. why 10. cause i said do, shut up.
    bool lets_pause;
    bool hoverPause;
    bool lets_back;
    bool lets_reset;

    std::vector<sf::FloatRect> clickBox; //might be useless cause click is for shooting only
    

    int p1;
    int p2;
    std::shared_ptr<Context> the_context;
    std::vector<sf::Text> texts;
    std::vector<std::string> strings;
    std::vector<sf::Sprite> sprites_ui;
    
    // not our classes below -pon
    std::shared_ptr<GameLogic> wasit;
    std::shared_ptr<Meja> mejaBilliard;
    std::vector<Lubang> lubangBilliard;
    std::vector<Bola> daftarBola;
    std::shared_ptr<cue> stick;

    std::array<sf::Texture, 16> texBola;
    std::array<const sf::Texture*, 16> ptrBola;
    
    float totalRunTime;

    extra::EfekSuara sfx;
    bool adaAudio;

    public:
    Layar_Bermain (std::shared_ptr<Context> &context): the_context(context){}
    ~Layar_Bermain(){}

    void Init() override
    {
        totalRunTime = 0.f;
        lets_back = false;
        lets_pause = false;
        lets_reset = false;
        hoverPause = false;
        p1 = 0;
        p2 = 0;
        
        the_context->the_asset->AddTexture(50,"assets/bg/Layar_Bermain.png");
        
        the_context->the_asset->AddTexture(51,"assets/UI_Bermain/p1_0.png");
        the_context->the_asset->AddTexture(52,"assets/UI_Bermain/p1_1.png");
        the_context->the_asset->AddTexture(53,"assets/UI_Bermain/p2_0.png");
        the_context->the_asset->AddTexture(54,"assets/UI_Bermain/p2_1.png");
        
        the_context->the_asset->AddTexture(55,"assets/images/table.png");
        the_context->the_asset->AddTexture(56,"assets/images/cue.png");
        
        the_context->the_asset->AddTexture(57,"assets/UI_Bermain/pause_Button_0.png");
        the_context->the_asset->AddTexture(58,"assets/UI_Bermain/pause_Button_1.png");

        // the_context->the_asset->AddTexture(71,"assets/images/table.png");
        
        sf::Sprite sprite1(the_context->the_asset->GetTexture(50));
        sprites_ui.push_back(sprite1); // [0] the background
        sprite1.setTexture(the_context->the_asset->GetTexture(55),true);
        sprites_ui.push_back(sprite1); // [1] table
        sprite1.setTexture(the_context->the_asset->GetTexture(51),true);
        sprites_ui.push_back(sprite1); // [2] p1
        sprite1.setTexture(the_context->the_asset->GetTexture(53),true);
        sprites_ui.push_back(sprite1); // [3] p2
        sprite1.setTexture(the_context->the_asset->GetTexture(57),true);
        sprites_ui.push_back(sprite1); // [4] pause button

        // urut draw: bg, table, player icon 1,2, timer, pause button, scorecounter,cue
        
        sprites_ui[1].setPosition({210.f,165.f});        
        sprites_ui[2].setPosition({15.f,15.f});        
        sprites_ui[3].setPosition({1765.f,925.f});        
        sprites_ui[4].setPosition({1770.f,1.f});        
        
        if (the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing){
            the_context->the_asset->sounds[0]->stop();
        }
        the_context->the_asset->sounds[1]->setVolume(50);
        the_context->the_asset->sounds[1]->play();
        
        
        
        sf::FloatRect box(sprites_ui[4].getPosition(), sprites_ui[4].getGlobalBounds().size);
        clickBox.push_back(box); // [0] pause box
        
        
        // not our code below -pon
        for (int n = 0; n < 16; ++n) {
            std::string file = (n == 0) ? "assets/images/cue_ball.png"
                                        : "assets/images/ball_" + std::to_string(n) + ".png";
            the_context->the_asset->AddTexture(60 + n, file);
            ptrBola[n] = &the_context->the_asset->GetTexture(60 + n);
            std::cout << "loaded texture for ball " << n << ": " << file << "\n";
        }
        
        
        ptrBola.fill(nullptr);
        
        mejaBilliard = std::move(the_ukur.makeMeja());

        extra::susunBola(daftarBola, mejaBilliard.get(), the_ukur.get_CueStartPos(), the_ukur.footSpot(), ptrBola, -1.f);
        
        stick = std::move(the_ukur.makeCue(daftarBola));
        stick->setTexture(&the_context->the_asset->GetTexture(56));





        Koordinat titikAwalPutih = the_ukur.get_CueStartPos();
        Koordinat titikApex = the_ukur.footSpot();
        wasit = std::move(std::make_shared<GameLogic>(lubangBilliard, titikAwalPutih, titikApex));

        adaAudio = sfx.muat(
            "assets/sfx_billiard/bola_hit3.wav",
            "assets/sfx_billiard/bola_tabrak2.wav",
            "assets/sfx_billiard/bola_masuk.wav"
        );
    }

    void Process() override 
    {
        //not our code -pon
        sf::Vector2f mouseloc = the_context->the_window->getMousePosition();
        if (clickBox[0].contains(mouseloc)){
            hoverPause = true;
        } else {
            hoverPause = false;
            if (wasit->getState() == GameState::Aiming) {
                stick->setaktif(true);
                stick->ArahkankeMouse(the_context->the_window->getMousePosition());
            }
        }

        while (const std::optional event = the_context->the_window->getWindowEvent()){

            // bool narik_cue = false;
            if (event->is<sf::Event::Closed>()){
            the_context->the_layar->HapusSemua();
            } else if (event->is<sf::Event::Resized>()){
                std::cout<<"resizing";
                the_context->the_window->adjustLetterbox();
            } else if (const auto* pressed_key = event->getIf<sf::Event::KeyPressed>()){ //press
                std::cout<<"pressed_key: "<<sf::Keyboard::getDescription(pressed_key->scancode).toAnsiString()<<"\n";
                // check the scancodes
                switch (pressed_key->scancode)
                {
                case sf::Keyboard::Scancode::F11:
                    the_context->the_window->fullScreen();
                    the_context->the_window->adjustLetterbox();
                    break;
                case sf::Keyboard::Scancode::P:
                    if (the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing)
                    {
                        the_context->the_asset->sounds[0]->pause();
                    }
                    else {
                        the_context->the_asset->sounds[0]->play();
                    }
                    break;    
                case sf::Keyboard::Scancode::O:
                    lets_pause = true;
                    break;
                default:
                    break;
                }
            } else if (const auto* clicked = event->getIf<sf::Event::MouseButtonPressed>()){
                if (clicked->button == sf::Mouse::Button::Left) {
                    const sf::Vector2f clickPoint = the_context->the_window->clickWhere(clicked);
                    if (clickBox[0].contains(clickPoint)){
                        lets_pause = true;
                    } else if (wasit->getState() == GameState::Aiming) {
                        stick->mulaiTarik();
                        // narik_cue = true;
                    } 
                }
            } else if (const auto* unclick = event->getIf<sf::Event::MouseButtonReleased>()){
                // if (narik_cue){
                    if (unclick->button == sf::Mouse::Button::Left && wasit->getState() == GameState::Aiming) {
                        sf::Vector2f dorongan = stick->lepas_tembak(); 
                        if (dorongan.x != 0.f || dorongan.y != 0.f) {
                            daftarBola[0].pukul(dorongan);
                            wasit->onShotTaken(daftarBola);
                            sfx.pukul->play();
                        }
                    }            
                // }
            }
        }    
        
        const int jumlahAktifSebelum = extra::hitungBolaAktif(daftarBola);        

        if (wasit->getCurrentPlayer() == 1) {
            p1 = 1;
            p2 = 0;
        } else if (wasit->getCurrentPlayer() == 2) {
            p1 = 0;
            p2 = 1;
        } else {p1=0;p2=0;}

    }

    void Update(const sf::Time& deltaTime) override
    {
        if (hoverPause) {
            sprites_ui[4].setTexture(the_context->the_asset->GetTexture(58),true);
        } else {
            sprites_ui[4].setTexture(the_context->the_asset->GetTexture(57),true);
        }
        if (lets_pause){
            std::cout << "lets pause\n";
            the_context->the_layar->Tambah(std::make_unique<Layar_Pause>(the_context));
            lets_pause = false;
        }

        switch (p1)
        {
        case 0:
            sprites_ui[2].setTexture(the_context->the_asset->GetTexture(51),true);
            sprites_ui[2].setPosition({15.f-1.f,15.f-1.f});        
            break;
        case 1:
            sprites_ui[2].setTexture(the_context->the_asset->GetTexture(52),true);
            sprites_ui[2].setPosition({5.f-1.f,5.f-1.f});        
            break;
        default:
            break;
        }
        
        switch (p2)
        {
        case 0:
            sprites_ui[3].setTexture(the_context->the_asset->GetTexture(53),true);
            sprites_ui[3].setPosition({1755.f-1.f,915.f-1.f}); 
            break;
        case 1:
            sprites_ui[3].setTexture(the_context->the_asset->GetTexture(54),true);
            sprites_ui[3].setPosition({1755.f-1.f,915.f-1.f}); 
            break;
        default:
            break;
        }


        // we dont use pause overlay. add later if needed
        wasit->update(daftarBola, deltaTime.asSeconds());
        stick->update(deltaTime.asSeconds());
        totalRunTime += deltaTime.asSeconds();
    }

    void Draw() override 
    {
        the_context->the_window->windowClear();
        for (const auto& thing : sprites_ui) {
            the_context->the_window->windowDraw(thing);
        }
        for (size_t i = 0; i < daftarBola.size(); ++i) {
            if (daftarBola[i].isAktif()) { 
                the_context->the_window->windowDraw(daftarBola[i].getSprite());
            }
        }
        the_context->the_window->windowDraw(stick->getSprite());

        // not our code below -pon
        sf::VertexArray garisBantu(sf::PrimitiveType::Lines, 2);
        if (wasit->getState() == GameState::Aiming) {
            sf::Vector2f posisiBolaPutih = daftarBola[0].getPosisiSFML();
            sf::Vector2f arahBidik = the_context->the_window->getMousePosition() - posisiBolaPutih;
            float panjangArah = std::sqrt(arahBidik.x * arahBidik.x + arahBidik.y * arahBidik.y);
            if (panjangArah > 1.f) {
                sf::Vector2f arahSatuan = arahBidik / panjangArah;
                const float PANJANG_GARIS_BANTU = 1200.f;
                garisBantu[0].position = posisiBolaPutih;
                garisBantu[0].color    = sf::Color(255, 255, 255, 180);
                garisBantu[1].position = posisiBolaPutih + arahSatuan * PANJANG_GARIS_BANTU;
                garisBantu[1].color    = sf::Color(255, 255, 255, 0);
                the_context->the_window->windowDraw(garisBantu);
            }
        }


        the_context->the_window->windowCDisplay();
    }
};
