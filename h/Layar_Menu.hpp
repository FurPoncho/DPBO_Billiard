#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <h/Layar_Bermain.hpp>
#include <h/Game.hpp>
#include <h/man_window.hpp>
#include <h/man_layar.hpp>
#include <h/man_asset.hpp>

#include <iostream>

class Layar_Menu : public Layar {
    private:
    std::vector<sf::FloatRect> clickBox;

    int mode_layar;
    int mode_layar_baru;
    int mode_ganti;
    bool confirm;
    std::shared_ptr<Context> the_context;
    // std::vector<sf::Text> texts;
    // std::vector<std::string> strings;
    std::vector<sf::Sprite> sprites;

    public:
    Layar_Menu(std::shared_ptr<Context> &context):
    the_context(context){
    };
    ~Layar_Menu(){};

    void Init() override
    {
        mode_layar = 0;
        mode_layar_baru = 0;
        mode_ganti = 0;
        confirm = false;
        the_context->the_asset->AddTexture(10,"assets/bg/Layar_Menu_default.png");
        the_context->the_asset->AddTexture(11,"assets/bg/Layar_Menu_1.png");
        the_context->the_asset->AddTexture(12,"assets/bg/Layar_Menu_2.png");
        the_context->the_asset->AddTexture(13,"assets/bg/Layar_Menu_3.png");
        
        sf::Sprite sprite1(the_context->the_asset->GetTexture(10));
        sprites.push_back(sprite1); // [0] menu bg
               
        if (!(the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing)){
            the_context->the_asset->sounds[0]->play();
        }

        sf::FloatRect box({710.f, 440.f}, {500.f, 150.f});
        clickBox.push_back(box); // [0] play box
        box.position = {710.f, 660.f};
        clickBox.push_back(box); // [1] setting box
        box.position = {710.f, 880.f};
        clickBox.push_back(box); // [2] exit box

    };
    
    void Process() override
    {
        while (const std::optional event = the_context->the_window->getWindowEvent()){
            if (event->is<sf::Event::Closed>()){
            the_context->the_layar->HapusSemua();
            }
            else if (event->is<sf::Event::Resized>()){
                std::cout<<"resizing\n";
                the_context->the_window->adjustLetterbox();
            }
            else if (const auto* clicked = event->getIf<sf::Event::MouseMoved>()){ //move
                sf::Vector2f mouseloc = the_context->the_window->getMousePosition();
                if (clickBox[0].contains(mouseloc)){
                    mode_layar_baru = 1;
                } else if (clickBox[1].contains(mouseloc)){
                    mode_layar_baru = 2;
                } else if (clickBox[2].contains(mouseloc)){
                    mode_layar_baru = 3;
                } 
            } 
            else if (const auto* clicked = event->getIf<sf::Event::MouseButtonPressed>()){
                if (clicked->button == sf::Mouse::Button::Left) {
                    const sf::Vector2f clickPoint = the_context->the_window->clickWhere(clicked);
                    if (clickBox[0].contains(clickPoint)){
                        mode_layar_baru = 1;
                        confirm = true;
                    } else if (clickBox[1].contains(clickPoint)){
                        mode_layar_baru = 2;
                        confirm = true;
                    } else if (clickBox[2].contains(clickPoint)){
                        mode_layar_baru = 3;
                        confirm = true;
                    } else {
                        mode_layar_baru = 0;
                    } 
                }
            }
            else if (const auto* terpencet = event->getIf<sf::Event::KeyPressed>()){ //press
                std::cout<<"terpencet haha: "<<sf::Keyboard::getDescription(terpencet->scancode).toAnsiString()<<"\n";
                // check the scancodes
                switch (terpencet->scancode)
                {
                case sf::Keyboard::Scancode::F11:
                    the_context->the_window->fullScreen();
                    the_context->the_window->adjustLetterbox();
                case sf::Keyboard::Scancode::Enter:
                    confirm = true;
                    break;
                    
                    // we should update the ui to say that pressing P will pause the music
                case sf::Keyboard::Scancode::P:
                    if (the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing)
                    {
                        the_context->the_asset->sounds[0]->pause();
                    }
                    else {
                        the_context->the_asset->sounds[0]->play();
                    }
                    break;
                case sf::Keyboard::Scancode::Up:
                    mode_ganti = -1;
                    break;
                case sf::Keyboard::Scancode::Down:
                    mode_ganti = 1;
                    break;
                default:
                    break;
                }
            } 
        }   
    };

    void Update(const sf::Time& deltaTime) override 
    {
        if (mode_ganti>0) mode_layar_baru = (mode_layar==0) ? 1 : (mode_layar==3) ? 1 : mode_layar+1;
        else if (mode_ganti<0) mode_layar_baru = (mode_layar==0) ? 1 : (mode_layar==1) ? 3 : mode_layar-1;
        mode_ganti=0;

        if (mode_layar != mode_layar_baru){
            mode_layar = mode_layar_baru;
            switch (mode_layar)
            {
            case 0:
                sprites[0].setTexture(the_context->the_asset->GetTexture(10));
                break;
            case 1:
                sprites[0].setTexture(the_context->the_asset->GetTexture(11));
                break;
            case 2:
                sprites[0].setTexture(the_context->the_asset->GetTexture(12));
                break;
            case 3:
                sprites[0].setTexture(the_context->the_asset->GetTexture(13));
                break;
            
            default:
                break;
            }
        }
        if (confirm)
        {
            switch (mode_layar)
            {
            case 1:
                the_context->the_layar->Tambah(std::make_unique<Layar_Bermain>(the_context));
                the_context->the_layar->Tambah(std::make_unique<Layar_Bermain>(the_context));
                break;
            case 2:
                std::cout<<"layar setting blm dibuat, sorry. btw pencet p untuk pause musik\n";
                // the_context->the_layar->Tambah(std::make_unique<Layar_Setting>(the_context));
                break;
            case 3:
                the_context->the_layar->HapusSemua(); 
                break;
            default:
                break;
            }
            confirm = false;
        }
    };

    void Draw() override{
        the_context->the_window->windowClear();

        the_context->the_window->windowDraw(sprites[0]);
        the_context->the_window->windowCDisplay();
    };
};