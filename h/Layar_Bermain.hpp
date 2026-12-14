#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <h/Game.hpp>
#include <h/man_window.hpp>
#include <h/man_layar.hpp>
#include <h/man_asset.hpp>



#include <iostream>

#ifndef Con
#define Con
struct Context {
    std::unique_ptr<Manage_Window> the_window;
    std::unique_ptr<Manage_Layar> the_layar;
    std::unique_ptr<Manage_asset> the_asset;
    Context(){
        the_window = std::make_unique<sf::RenderWindow>();
        the_layar = std::make_unique<Manage_Layar>();
        the_asset = std::make_unique<Manage_asset>();
    }
};  
#endif

class Layar_Bermain : public Layar {
    private:
    int mode_background;
    int p1;
    int p2;
    std::shared_ptr<Context> the_context;
    std::vector<sf::Text> texts;
    std::vector<std::string> strings;
    std::vector<sf::Sprite> sprites;

    public:
    Layar_Bermain(std::shared_ptr<Context> &context);
    ~Layar_Bermain();

    void Init() override;

    void Process() override ;

    void Update(const sf::Time& deltaTime) override;

    void Draw() override ;
};
