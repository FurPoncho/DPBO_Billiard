#pragma once
#include <SFML/Graphics.hpp>

class Manage_Window
{
private:
sf::RenderWindow window;

const sf::Vector2f wantedSize{1920.f,1080.f};
const sf::Vector2u windowSize {1280u,720u};
const char* const windowTitle = "TOP DOWN BILLIARD";

public:
    Manage_Window(/* args */);
    ~Manage_Window();

    void adjustLetterbox(sf::RenderWindow& window);

    bool isWindowOpen();
    void windowClose();

};



Manage_Window::Manage_Window(/* args */)
{
    window.create(sf::VideoMode(windowSize),windowTitle,sf::Style::Default,sf::State::Windowed);
    window.setFramerateLimit(60);
    adjustLetterbox(window);

}

Manage_Window::~Manage_Window()
{
}

void Manage_Window::adjustLetterbox(sf::RenderWindow& window)
{
    const sf::Vector2u size = window.getSize();
    if (size.x == 0 || size.y == 0 ) return;

    const float windowRatio = static_cast<float>(size.x)/static_cast<float>(size.y);
    const float wantedRatio = wantedSize.x/wantedSize.y;

    sf::FloatRect viewport({0.f,0.f},{1.f,1.f});
    if (windowRatio > wantedRatio){
        viewport.size.x     = wantedRatio / windowRatio;
        viewport.position.x = (1.f - viewport.size.x) / 2.f;
    } else {
        viewport.size.y =  windowRatio / wantedRatio;
        viewport.position.y = (1.f - viewport.size.y) / 2.f;
    }

    sf::View view(sf::FloatRect({0.f,0.f},wantedSize));
    view.setViewport(viewport);
    window.setView(view);
}

bool Manage_Window::isWindowOpen() 
{
    return window.isOpen();
}

void Manage_Window::windowClose()
{
    window.close();
}
