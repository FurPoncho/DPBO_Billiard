#pragma once
#include <memory>
#include <vector>
#include <h/Context.hpp>
#include "h/man_measure.hpp"
#include "h/Extra.hpp"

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
    bool lets_back;
    bool lets_reset;

    // std::vector<sf::FloatRect> clickBox; //might be useless cause click is for shooting only
    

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

    std::array<const sf::Texture*, 16> ptrBola;
    

    public:
    Layar_Bermain (std::shared_ptr<Context> &context): the_context(context){}
    ~Layar_Bermain(){}

    void Init() override
    {
        lets_back,lets_pause,lets_reset = false;
        p1 = 0;
        p2 = 0;
        
        the_context->the_asset->AddTexture(50,"assets/bg/Layar_Bermain.png");
        
        the_context->the_asset->AddTexture(51,"assets/UI_Bermain/p1_0.png");
        the_context->the_asset->AddTexture(52,"assets/UI_Bermain/p1_1.png");
        the_context->the_asset->AddTexture(53,"assets/UI_Bermain/p2_0.png");
        the_context->the_asset->AddTexture(54,"assets/UI_Bermain/p2_1.png");
        
        the_context->the_asset->AddTexture(55,"assets/images/table.png");
        the_context->the_asset->AddTexture(56,"assets/images/cue.png");
        

        // the_context->the_asset->AddTexture(71,"assets/images/table.png");
        
        sf::Sprite sprite1(the_context->the_asset->GetTexture(50));
        sprites_ui.push_back(sprite1); // [0] the background
        sprite1.setTexture(the_context->the_asset->GetTexture(55),true);
        sprites_ui.push_back(sprite1); // [1] table
        sprite1.setTexture(the_context->the_asset->GetTexture(51),true);
        sprites_ui.push_back(sprite1); // [2] p1
        sprite1.setTexture(the_context->the_asset->GetTexture(53),true);
        sprites_ui.push_back(sprite1); // [3] p2

        // urut draw: bg, table, player icon 1,2, timer, pause button, scorecounter,cue
        
        sprites_ui[1].setPosition({210.f-1.f,165.f-1.f});        
        sprites_ui[2].setPosition({15.f-1.f,15.f-1.f});        
        sprites_ui[3].setPosition({1765.f-1.f,925.f-1.f});        
        
        if (the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing){
            the_context->the_asset->sounds[0]->stop();
        }
        the_context->the_asset->sounds[1]->setVolume(50);
        the_context->the_asset->sounds[1]->play();
        
        
        
        
        
        // not our code below -pon
        // const float PAUSE_X = 1830.f, PAUSE_Y = 14.f, PAUSE_W = 70.f, PAUSE_H = 46.f;
        // sf::RectangleShape panelPause({PAUSE_W, PAUSE_H});
        // panelPause.setPosition({PAUSE_X, PAUSE_Y});
        // panelPause.setFillColor(sf::Color(0, 0, 0, 150));
        // const sf::FloatRect box ({PAUSE_X, PAUSE_Y}, {PAUSE_W, PAUSE_H});
        // clickBox.push_back(box); // [0] pause box
        
        // sf::RectangleShape tombolRestart({250.f, 60.f});
        // tombolRestart.setFillColor(sf::Color(40, 160, 40));
        // tombolRestart.setPosition({835.f, 650.f});
        // clickBox.push_back(tombolRestart.getGlobalBounds()); // [1] restart box
        
        ptrBola.fill(nullptr);
        
        mejaBilliard = std::move(the_ukur.makeMeja());

        extra::susunBola(daftarBola, mejaBilliard.get(), the_ukur.get_CueStartPos(), the_ukur.footSpot(), ptrBola, -1.f);
        
        stick = std::move(the_ukur.makeCue(daftarBola));
        stick->setTexture(&the_context->the_asset->GetTexture(56));





        Koordinat titikAwalPutih = the_ukur.get_CueStartPos();
        Koordinat titikApex = the_ukur.footSpot();
        wasit = std::move(std::make_shared<GameLogic>(lubangBilliard, titikAwalPutih, titikApex));
    }

    void Process() override 
    {
        while (const std::optional event = the_context->the_window->getWindowEvent()){
            if (wasit->getState() == GameState::Aiming) {
                stick->setaktif(true);
                stick->ArahkankeMouse(the_context->the_window->getMousePosition());
            }

            if (event->is<sf::Event::Closed>()){
            the_context->the_layar->HapusSemua();
            } else if (event->is<sf::Event::Resized>()){
                std::cout<<"resizing";
                the_context->the_window->adjustLetterbox();
            } else if (const auto* pressed_key = event->getIf<sf::Event::KeyPressed>()){
                std::cout<<"pressed_key: "<<sf::Keyboard::getDescription(pressed_key->scancode).toAnsiString()<<"\n";
                // check the scancodes
                switch (pressed_key->scancode)
                {
                case sf::Keyboard::Scancode::F11:
                    the_context->the_window->fullScreen();
                    the_context->the_window->adjustLetterbox();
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
                default:
                    break;
                }
            } else if (const auto* clicked = event->getIf<sf::Event::MouseButtonPressed>()){
                // if (clicked->button == sf::Mouse::Button::Left) {
                //     const sf::Vector2f clickPoint = the_context->the_window->clickWhere(clicked);
                //     if (clickBox[0].contains(clickPoint)){
                //         lets_pause = true;
                //     } else if (clickBox[1].contains(clickPoint)){
                //         lets_reset = true;
                //     } 
                // }
            } else if (const auto* clicked = event->getIf<sf::Event::MouseButtonReleased>()){
                if (clicked->button == sf::Mouse::Button::Left) {

                }            
            }
        }                
    }

    void Update(const sf::Time& deltaTime) override
    {
        if (lets_pause){
            // the_context->the_layar->Tambah(std::make_unique<layar_Pause>(the_context));
            std::cout << "Layar_Pause blm dibuat\n";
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
        the_context->the_window->windowCDisplay();
    }
};
