#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <h/Layar_Bermain.hpp>
#include <h/man_asset.hpp>
#include <h/man_layar.hpp>

#ifndef Con
#define Con
struct Context{
    std::unique_ptr<sf::RenderWindow> the_window;
    std::unique_ptr<Manage_Layar> the_layar;
    std::unique_ptr<Manage_asset> the_asset;
    Context(){
        the_window = std::make_unique<sf::RenderWindow>();
        the_layar = std::make_unique<Manage_Layar>();
        the_asset = std::make_unique<Manage_asset>();
    }
};  
#endif

class Game{
public:
    Game();
    ~Game();
    void Run();
private:
    std::shared_ptr<Context> the_context;

    // note, const second per frame to make sure game dont update too often -pon
    const sf::Time SPF = sf::seconds(1.f/60.f);
    // for test sake, its 30fps for now, change before present -pon
};
