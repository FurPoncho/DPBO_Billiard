#include <h/Game.hpp>



Game::Game():the_context(std::make_shared<Context>()) 
{
        the_context->the_window->create(sf::VideoMode({1600,900}),"Top Down Billiard",sf::Style::Close);
        the_context->the_window->setView(sf::View(sf::FloatRect({0.f, 0.f},{1600.f, 900.f})));
        // the_context->the_layar->Tambah(std::make_unique<Layar_Menu>(the_context));
        the_context->the_layar->Tambah(std::make_unique<Layar_Bermain>(the_context));


        // 3.1 newest feature, but we already implemented the old way, sunk cost fallacy
        // the_context->the_window->setFramerateLimit(60);

        the_context->the_asset->AddSoundBuffer(1,"assets/sfx_billiard/bgm_utama.ogg");
        auto sound1 = std::make_shared<sf::Sound>(the_context->the_asset->GetBuffer(1));
        the_context->the_asset->sounds.push_back(sound1);
        the_context->the_asset->sounds[0]->setLooping(true);
        the_context->the_asset->sounds[0]->play(); 

        the_context->the_asset->AddFont(10,"assets/font/ARIAL.TTF");
    }
    
Game::~Game(){}

void Game::Run(){
        // apparently 3.1 has new feature called framerate. 
        // these entire SPF thing is obsolete.
        sf::Clock clock;
        sf::Time TimeSinceLastFrame = sf::Time::Zero;
    
        while (the_context->the_window->isOpen()){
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
                    the_context->the_window->close();
                }              
            } 
        }
    }
