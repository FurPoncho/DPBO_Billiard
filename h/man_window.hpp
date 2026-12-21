#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

class Manage_Window
{
private:
sf::RenderWindow window;
bool isfullscreen;

const sf::Vector2f wantedSize{1920.f,1080.f};
const sf::Vector2u windowSize {1280u,720u};
const char* const windowTitle = "TOP DOWN BILLIARD";

public:
    Manage_Window();
    ~Manage_Window();

    void adjustLetterbox();
    void fullScreen();

    bool isWindowOpen();
    void windowClose();

    std::optional<sf::Event> getWindowEvent();
    sf::Vector2f clickWhere (const sf::Event::MouseButtonPressed* click);

    void windowClear();
    void windowDraw(const sf::Drawable& drawable, const sf::RenderStates& states = sf::RenderStates::Default);
    void windowCDisplay();

    sf::Vector2f getMousePosition();
    sf::RenderWindow& getRenderWindow() { return window; }
};



Manage_Window::Manage_Window()
{
    window.create(sf::VideoMode(windowSize),windowTitle,sf::Style::Default,sf::State::Windowed);
    window.setFramerateLimit(60);
    adjustLetterbox();
    isfullscreen = false;


}
Manage_Window::~Manage_Window()
{

}

void Manage_Window::adjustLetterbox()
{
    std::cout<<"adjusting letterbox\n";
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
void Manage_Window::fullScreen()
{
    if (isfullscreen) {
        window.create(sf::VideoMode(windowSize),windowTitle,sf::Style::Default,sf::State::Windowed);
    } else {
        window.create(sf::VideoMode::getDesktopMode(),windowTitle,sf::Style::Default,sf::State::Fullscreen);
    }
    isfullscreen = !isfullscreen;
    window.setFramerateLimit(60);
    adjustLetterbox();
}

bool Manage_Window::isWindowOpen() 
{
    return window.isOpen();
}
void Manage_Window::windowClose()
{
    window.close();
}

std::optional<sf::Event> Manage_Window::getWindowEvent()
{
    return window.pollEvent();
}
sf::Vector2f Manage_Window::clickWhere(const sf::Event::MouseButtonPressed* click)
{
    return window.mapPixelToCoords(click->position);
}

void Manage_Window::windowClear()
{
    window.clear();
}
void Manage_Window::windowDraw(const sf::Drawable& drawable, const sf::RenderStates& states)
{
    window.draw(drawable,states);
}
void Manage_Window::windowCDisplay()
{
    window.display();
}

sf::Vector2f Manage_Window::getMousePosition()
{
    sf::Vector2i Mousepos = sf::Mouse::getPosition(window);
    return window.mapPixelToCoords(Mousepos);
}
