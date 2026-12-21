#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <h/Layar_Bermain.hpp>
#include <h/Layar_Menu.hpp>
#include <h/Game.hpp>
#include <h/man_window.hpp>
#include <h/man_layar.hpp>
#include <h/man_asset.hpp>

#include <iostream>

class Layar_Pause : public Layar {
    private:
    std::vector<sf::FloatRect> clickBox;

    int button_hover;
    int new_button_hover;
    int mode_ganti;

    int change_sound;
    bool confirm;


    std::shared_ptr<Context> the_context;
    std::vector<sf::Sprite> sprites;

    public:
    Layar_Pause(std::shared_ptr<Context> &context):
    the_context(context){
    };
    ~Layar_Pause(){};

    void Init() override
    {
        button_hover = 0;
        new_button_hover = 0;
        mode_ganti = 0;
        change_sound = 0;
        confirm = false;

        the_context->the_asset->AddTexture(110,"assets/bg/pause_menu_default.png");
        the_context->the_asset->AddTexture(111,"assets/bg/pause_menu_1.png");
        the_context->the_asset->AddTexture(112,"assets/bg/pause_menu_2.png");
        the_context->the_asset->AddTexture(113,"assets/bg/pause_menu_3.png");
        
        the_context->the_asset->AddTexture(121,"assets/bg/volume_box_1.png");
        the_context->the_asset->AddTexture(122,"assets/bg/volume_box_2.png");
        the_context->the_asset->AddTexture(123,"assets/bg/volume_box_3.png");
        the_context->the_asset->AddTexture(124,"assets/bg/volume_box_4.png");
        the_context->the_asset->AddTexture(125,"assets/bg/volume_box_5.png");
        the_context->the_asset->AddTexture(126,"assets/bg/volume_box_6.png");
        the_context->the_asset->AddTexture(127,"assets/bg/volume_box_7.png");
        the_context->the_asset->AddTexture(128,"assets/bg/volume_box_8.png");
        the_context->the_asset->AddTexture(129,"assets/bg/volume_box_9.png");
        the_context->the_asset->AddTexture(130,"assets/bg/volume_box_10.png");
        
        the_context->the_asset->AddTexture(131,"assets/bg/mute_0.png");
        the_context->the_asset->AddTexture(132,"assets/bg/mute_1.png");


        sf::Sprite sprite1(the_context->the_asset->GetTexture(110));
        sprites.push_back(sprite1); // [0] pause menu background
        sprite1.setTexture(the_context->the_asset->GetTexture(130),true);
        sprites.push_back(sprite1); // [1] volume box
        sprite1.setTexture(the_context->the_asset->GetTexture(131),true);
        sprites.push_back(sprite1); // [2] mute box

        sprites[0].setPosition({210.f, 165.f});
        sprites[1].setPosition({1055.f, 393.f});
        sprites[2].setPosition({1261.f, 515.f});

        sf::FloatRect box({264.f, 381.f}, {630.f, 121.f});
        clickBox.push_back(box); // [0] resume box
        box.position = {264.f, 548.f};
        clickBox.push_back(box); // [1] restart box
        box.position = {264.f, 715.f};
        clickBox.push_back(box); // [2] return box

        box = { { 1308.f, 519.f }, { 84.f, 42.f } };
        clickBox.push_back(box); // [3] mute box

        box = { { 1113.f, 613.f }, { 69.f, 42.f } };
        clickBox.push_back(box); // [4] volume_1 box
        box.position = { 1210.f, 613.f };
        clickBox.push_back(box); // [5] volume_2 box
        box.position = { 1308.f, 613.f };
        clickBox.push_back(box); // [6] volume_3 box
        box.position = { 1405.f, 613.f };
        clickBox.push_back(box); // [7] volume_4 box
        box.position = { 1502.f, 613.f };
        clickBox.push_back(box); // [8] volume_5 box
        box.position = { 1113.f, 674.f };
        clickBox.push_back(box); // [9] volume_6 box
        box.position = { 1210.f, 674.f };
        clickBox.push_back(box); // [10] volume_7 box
        box.position = { 1308.f, 674.f };
        clickBox.push_back(box); // [11] volume_8 box
        box.position = { 1405.f, 674.f };
        clickBox.push_back(box); // [12] volume_9 box
        box.position = { 1502.f, 674.f };
        clickBox.push_back(box); // [13] volume_10 box

        box = { { 1055.f, 165.f }, { 690.f, 750.f } };
        clickBox.push_back(box); // [14] Scanner, right side

        // setting the starting texture based on global volume and mute status -pon
        if (the_context->the_asset->GetMute()){
            sprites[2].setTexture(the_context->the_asset->GetTexture(132),true);
        } else {
            sprites[2].setTexture(the_context->the_asset->GetTexture(131),true);
        }

        switch (int(the_context->the_asset->GetVolume()))
        {
            case 10:
                sprites[1].setTexture(the_context->the_asset->GetTexture(121),true);
                break;
            case 20:
                sprites[1].setTexture(the_context->the_asset->GetTexture(122),true);
                break;
            case 30:
                sprites[1].setTexture(the_context->the_asset->GetTexture(123),true);
                break;
            case 40:
                sprites[1].setTexture(the_context->the_asset->GetTexture(124),true);
                break;
            case 50:
                sprites[1].setTexture(the_context->the_asset->GetTexture(125),true);
                break;
            case 60:
                sprites[1].setTexture(the_context->the_asset->GetTexture(126),true);
                break;
            case 70:
                sprites[1].setTexture(the_context->the_asset->GetTexture(127),true);
                break;
            case 80:
                sprites[1].setTexture(the_context->the_asset->GetTexture(128),true);
                break;
            case 90:
                sprites[1].setTexture(the_context->the_asset->GetTexture(129),true);
                break;
            case 100:
                sprites[1].setTexture(the_context->the_asset->GetTexture(130),true);
                break;

        }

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
                if (!(clickBox[14].contains(mouseloc))){
                    if (clickBox[0].contains(mouseloc)){
                        new_button_hover = 1;
                    } else if (clickBox[1].contains(mouseloc)){
                        new_button_hover = 2;
                    } else if (clickBox[2].contains(mouseloc)){
                        new_button_hover = 3;
                    } 
                }
            } else if (const auto* clicked = event->getIf<sf::Event::MouseButtonPressed>()){ //click
                if (clicked->button == sf::Mouse::Button::Left) {
                    const sf::Vector2f clickPoint = the_context->the_window->clickWhere(clicked);
                    if (!(clickBox[14].contains(clickPoint))){
                        if (clickBox[0].contains(clickPoint)){
                            new_button_hover = 1;
                            confirm = true;
                        } else if (clickBox[1].contains(clickPoint)){
                            new_button_hover = 2;
                            confirm = true;
                        } else if (clickBox[2].contains(clickPoint)){
                            new_button_hover = 3;
                            confirm = true;
                        } else {
                            new_button_hover = 0;
                        } 
                    } else {
                        if (clickBox[4].contains(clickPoint)){
                            change_sound = 1;
                        } else if (clickBox[5].contains(clickPoint)){
                            change_sound = 2;
                        } else if (clickBox[6].contains(clickPoint)){
                            change_sound = 3;
                        } else if (clickBox[7].contains(clickPoint)){
                            change_sound = 4;
                        } else if (clickBox[8].contains(clickPoint)){
                            change_sound = 5;
                        } else if (clickBox[9].contains(clickPoint)){
                            change_sound = 6;
                        } else if (clickBox[10].contains(clickPoint)){
                            change_sound = 7;
                        } else if (clickBox[11].contains(clickPoint)){
                            change_sound = 8;
                        } else if (clickBox[12].contains(clickPoint)){
                            change_sound = 9;
                        } else if (clickBox[13].contains(clickPoint)){
                            change_sound = 10;
                        } else if (clickBox[3].contains(clickPoint)){
                            change_sound = 11; // mute
                        }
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
                    } else {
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
        if (mode_ganti>0) new_button_hover = (button_hover==0) ? 1 : (button_hover==3) ? 1 : button_hover+1;
        else if (mode_ganti<0) new_button_hover = (button_hover==0) ? 1 : (button_hover==1) ? 3 : button_hover-1;
        mode_ganti=0;

        if (button_hover != new_button_hover){ // so we dont keep checking the switch.
            button_hover = new_button_hover;
            switch (button_hover)
            {
            case 0:
                sprites[0].setTexture(the_context->the_asset->GetTexture(110));
                break;
            case 1:
                sprites[0].setTexture(the_context->the_asset->GetTexture(111));
                break;
            case 2:
                sprites[0].setTexture(the_context->the_asset->GetTexture(112));
                break;
            case 3:
                sprites[0].setTexture(the_context->the_asset->GetTexture(113));
                break;
            
            default:
                break;
            }
        }

        if (confirm)
        {
            switch (button_hover)
            {
            case 1:
                the_context->the_layar->Hapus();
                break;
            case 2:
                std::cout << "reset game belom diimplementasikan\n";
                break;
            case 3:
                the_context->the_layar->HapusSemua();
                // layar menu gak mau dipanggil lagi. aneh
                // the_context->the_layar->Tambah(std::make_unique<Layar_Menu>(the_context)); 
                break;
            default:
                break;
            }
            confirm = false;
        }

        if (change_sound != 0){
            switch (change_sound)
            {
            case 1:
                the_context->the_asset->SetVolume(10.f);
                sprites[1].setTexture(the_context->the_asset->GetTexture(121),true);
                break;
            case 2:
                the_context->the_asset->SetVolume(20.f);
                sprites[1].setTexture(the_context->the_asset->GetTexture(122),true);
                break;
            case 3:
                the_context->the_asset->SetVolume(30.f);
                sprites[1].setTexture(the_context->the_asset->GetTexture(123),true);
                break;
            case 4:
                the_context->the_asset->SetVolume(40.f);
                sprites[1].setTexture(the_context->the_asset->GetTexture(124),true);
                break;
            case 5:
                the_context->the_asset->SetVolume(50.f);
                sprites[1].setTexture(the_context->the_asset->GetTexture(125),true);
                break;
            case 6:
                the_context->the_asset->SetVolume(60.f);
                sprites[1].setTexture(the_context->the_asset->GetTexture(126),true);
                break;
            case 7:
                the_context->the_asset->SetVolume(70.f);
                sprites[1].setTexture(the_context->the_asset->GetTexture(127),true);
                break;
            case 8:
                the_context->the_asset->SetVolume(80.f);
                sprites[1].setTexture(the_context->the_asset->GetTexture(128),true);
                break;
            case 9:
                the_context->the_asset->SetVolume(90.f);
                sprites[1].setTexture(the_context->the_asset->GetTexture(129),true);
                break;
            case 10:
                the_context->the_asset->SetVolume(100.f);
                sprites[1].setTexture(the_context->the_asset->GetTexture(130),true);
                break;
            case 11:
                the_context->the_asset->SetMute();
                if (the_context->the_asset->GetMute()){
                    sprites[2].setTexture(the_context->the_asset->GetTexture(132),true);
                } else {
                    sprites[2].setTexture(the_context->the_asset->GetTexture(131),true);
                }
                break;
            default:
                break;
            }
            change_sound = 0;
        }


    };

    void Draw() override{
        // the_context->the_window->windowClear(); // so the previous layar still shows behind the pause menu
        for (const auto& thing : sprites){
            the_context->the_window->windowDraw(thing);
        }
        the_context->the_window->windowCDisplay();
    };
};