#pragma once
#include <memory>
// #include <h/Layar_Bermain.hpp>
#include <h/Layar_Menu.hpp>
#include <h/Context.hpp>

class Game{
public:
    Game():the_context(std::make_shared<Context>())
    {
        the_context->the_layar->Tambah(std::make_unique<Layar_Menu>(the_context));
        // the_context->the_layar->Tambah(std::make_unique<Layar_Bermain>(the_context));

        // the_context->the_asset->AddSoundBuffer(1,"assets/sfx_billiard/bgm_utama.ogg");
        the_context->the_asset->AddSoundBuffer(1,"assets/sfx_billiard/loaf.wav");
        auto sound1 = std::make_shared<sf::Sound>(the_context->the_asset->GetBuffer(1));
        the_context->the_asset->sounds.push_back(sound1); // [0] bgm utama

        the_context->the_asset->AddSoundBuffer(2,"assets/sfx_billiard/hotel.wav");
        sound1 = std::make_shared<sf::Sound>(the_context->the_asset->GetBuffer(2));
        sound1->setLooping(true);
        the_context->the_asset->sounds.push_back(sound1); // [1] bgm bermain

        the_context->the_asset->sounds[0]->setLooping(true);
        the_context->the_asset->sounds[0]->play(); 

        the_context->the_asset->AddFont(10,"assets/font/ARIAL.TTF");
    }

    ~Game(){};

    void Run()
    {
        sf::Clock clock;
        sf::Time TimeSinceLastFrame = sf::Time::Zero;
    
        while (the_context->the_window->isWindowOpen()){
            TimeSinceLastFrame += clock.restart();
            while (TimeSinceLastFrame > SPF){
                TimeSinceLastFrame -= SPF;

                the_context->the_layar->ProsesLayar();
                if (!the_context->the_layar->ApakahStackKosong()){
                    the_context->the_layar->GetLayarTeratas()->Process();
                    the_context->the_layar->GetLayarTeratas()->Update(SPF);
                    the_context->the_layar->GetLayarTeratas()->Draw();
                }
                else{
                    the_context->the_window->windowClose();
                }              
            } 
        }
    }

private:
    std::shared_ptr<Context> the_context;

    // note, const second per frame to make sure game dont update too often -pon
    const sf::Time SPF = sf::seconds(1.f/60.f);
};
