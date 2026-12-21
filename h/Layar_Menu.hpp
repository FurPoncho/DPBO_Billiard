#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <iostream>
#include <h/Layar_Bermain.hpp>
#include <h/Context.hpp>
#include <h/man_window.hpp>
#include <h/man_layar.hpp>
#include <h/man_asset.hpp>

class Layar_Menu : public Layar {
private:
    std::vector<sf::FloatRect> clickBox;

    int mode_layar = 0;
    int mode_layar_baru = 0;
    int mode_ganti = 0;
    bool confirm = false;
    bool showSettings = false;
    bool musicEnabled = true;

    std::shared_ptr<Context> the_context;
    std::vector<sf::Sprite> sprites;

    // Settings overlay UI
    sf::RectangleShape settingsOverlay;
    sf::RectangleShape settingsPanel;
    sf::RectangleShape btnToggleMusic;
    sf::RectangleShape btnCloseSettings;
    std::optional<sf::Text> txtSettingsTitle;
    std::optional<sf::Text> txtControls;
    std::optional<sf::Text> txtToggleMusic;
    std::optional<sf::Text> txtCloseSettings;

public:
    Layar_Menu(std::shared_ptr<Context>& context) : the_context(context) {}
    ~Layar_Menu() override = default;

    void Init() override {
        mode_layar = 0;
        mode_layar_baru = 0;
        mode_ganti = 0;
        confirm = false;
        showSettings = false;

        the_context->the_asset->AddTexture(10, "assets/bg/Layar_Menu_default.png");
        the_context->the_asset->AddTexture(11, "assets/bg/Layar_Menu_1.png");
        the_context->the_asset->AddTexture(12, "assets/bg/Layar_Menu_2.png");
        the_context->the_asset->AddTexture(13, "assets/bg/Layar_Menu_3.png");

        sprites.clear();
        sf::Sprite sprite1(the_context->the_asset->GetTexture(10));
        sprites.push_back(sprite1);

        clickBox.clear();
        sf::FloatRect box({710.f, 440.f}, {500.f, 150.f});
        clickBox.push_back(box); // [0] play
        box.position = {710.f, 660.f};
        clickBox.push_back(box); // [1] settings
        box.position = {710.f, 880.f};
        clickBox.push_back(box); // [2] exit

        // Setup settings overlay
        settingsOverlay.setSize({1920.f, 1080.f});
        settingsOverlay.setFillColor(sf::Color(0, 0, 0, 175));

        settingsPanel.setSize({760.f, 520.f});
        settingsPanel.setPosition({580.f, 280.f});
        settingsPanel.setFillColor(sf::Color(24, 34, 28, 245));
        settingsPanel.setOutlineThickness(3.f);
        settingsPanel.setOutlineColor(sf::Color(215, 175, 65));

        const sf::Font& font = the_context->the_asset->GetFont(10);

        txtSettingsTitle.emplace(font, "SETTINGS & CONTROLS", 40);
        txtSettingsTitle->setFillColor(sf::Color(255, 215, 0));
        auto tb = txtSettingsTitle->getLocalBounds();
        txtSettingsTitle->setOrigin({tb.position.x + tb.size.x / 2.f, tb.position.y + tb.size.y / 2.f});
        txtSettingsTitle->setPosition({960.f, 335.f});

        txtControls.emplace(font,
            "Controls:\n"
            "  - Aim & Shoot : Drag & Release Left Mouse\n"
            "  - Ball-in-Hand: Left Click to Place Cue Ball\n"
            "  - Pause Menu  : Press 'O' or Click Pause Button\n"
            "  - Fullscreen  : Press 'F11'\n"
            "  - Toggle Music: Press 'P'",
            24);
        txtControls->setFillColor(sf::Color(235, 235, 235));
        txtControls->setPosition({640.f, 400.f});

        btnToggleMusic.setSize({300.f, 60.f});
        btnToggleMusic.setPosition({640.f, 690.f});
        btnToggleMusic.setFillColor(sf::Color(45, 130, 75));

        txtToggleMusic.emplace(font, "MUSIC: ON", 26);
        txtToggleMusic->setFillColor(sf::Color::White);
        tb = txtToggleMusic->getLocalBounds();
        txtToggleMusic->setOrigin({tb.position.x + tb.size.x / 2.f, tb.position.y + tb.size.y / 2.f});
        txtToggleMusic->setPosition({790.f, 720.f});

        btnCloseSettings.setSize({300.f, 60.f});
        btnCloseSettings.setPosition({980.f, 690.f});
        btnCloseSettings.setFillColor(sf::Color(160, 60, 60));

        txtCloseSettings.emplace(font, "BACK", 26);
        txtCloseSettings->setFillColor(sf::Color::White);
        tb = txtCloseSettings->getLocalBounds();
        txtCloseSettings->setOrigin({tb.position.x + tb.size.x / 2.f, tb.position.y + tb.size.y / 2.f});
        txtCloseSettings->setPosition({1130.f, 720.f});
    }

    void Start() override {
        if (the_context->the_asset->sounds.size() > 1 &&
            the_context->the_asset->sounds[1]->getStatus() == sf::SoundSource::Status::Playing) {
            the_context->the_asset->sounds[1]->stop();
        }
        if (musicEnabled && !the_context->the_asset->sounds.empty() &&
            the_context->the_asset->sounds[0]->getStatus() != sf::SoundSource::Status::Playing) {
            the_context->the_asset->sounds[0]->play();
        }
    }

    void Process() override {
        while (const std::optional event = the_context->the_window->getWindowEvent()) {
            sf::Vector2f mouseloc = the_context->the_window->getMousePosition();
            if (!showSettings) {
                if (clickBox[0].contains(mouseloc)) {
                    mode_layar_baru = 1;
                } else if (clickBox[1].contains(mouseloc)) {
                    mode_layar_baru = 2;
                } else if (clickBox[2].contains(mouseloc)) {
                    mode_layar_baru = 3;
                }
            }

            if (event->is<sf::Event::Closed>()) {
                the_context->the_layar->HapusSemua();
            } else if (event->is<sf::Event::Resized>()) {
                the_context->the_window->adjustLetterbox();
            } else if (const auto* terpencet = event->getIf<sf::Event::KeyPressed>()) {
                switch (terpencet->scancode) {
                    case sf::Keyboard::Scancode::F11:
                        the_context->the_window->fullScreen();
                        break;
                    case sf::Keyboard::Scancode::Escape:
                        if (showSettings) showSettings = false;
                        break;
                    case sf::Keyboard::Scancode::Enter:
                        if (!showSettings) confirm = true;
                        break;
                    case sf::Keyboard::Scancode::P:
                        toggleMusic();
                        break;
                    case sf::Keyboard::Scancode::Up:
                        if (!showSettings) mode_ganti = -1;
                        break;
                    case sf::Keyboard::Scancode::Down:
                        if (!showSettings) mode_ganti = 1;
                        break;
                    default:
                        break;
                }
            } else if (const auto* clicked = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (clicked->button == sf::Mouse::Button::Left) {
                    const sf::Vector2f clickPoint = the_context->the_window->clickWhere(clicked);
                    if (showSettings) {
                        if (btnToggleMusic.getGlobalBounds().contains(clickPoint)) {
                            toggleMusic();
                        } else if (btnCloseSettings.getGlobalBounds().contains(clickPoint)) {
                            showSettings = false;
                        }
                    } else {
                        if (clickBox[0].contains(clickPoint)) {
                            mode_layar_baru = 1;
                            confirm = true;
                        } else if (clickBox[1].contains(clickPoint)) {
                            mode_layar_baru = 2;
                            confirm = true;
                        } else if (clickBox[2].contains(clickPoint)) {
                            mode_layar_baru = 3;
                            confirm = true;
                        } else {
                            mode_layar_baru = 0;
                        }
                    }
                }
            }
        }
    }

    void Update(const sf::Time& /*deltaTime*/) override {
        if (mode_ganti > 0) mode_layar_baru = (mode_layar == 0) ? 1 : (mode_layar == 3) ? 1 : mode_layar + 1;
        else if (mode_ganti < 0) mode_layar_baru = (mode_layar == 0) ? 1 : (mode_layar == 1) ? 3 : mode_layar - 1;
        mode_ganti = 0;

        if (mode_layar != mode_layar_baru) {
            mode_layar = mode_layar_baru;
            switch (mode_layar) {
                case 0: sprites[0].setTexture(the_context->the_asset->GetTexture(10)); break;
                case 1: sprites[0].setTexture(the_context->the_asset->GetTexture(11)); break;
                case 2: sprites[0].setTexture(the_context->the_asset->GetTexture(12)); break;
                case 3: sprites[0].setTexture(the_context->the_asset->GetTexture(13)); break;
                default: break;
            }
        }

        if (confirm) {
            switch (mode_layar) {
                case 1:
                    the_context->the_layar->Tambah(std::make_unique<Layar_Bermain>(the_context));
                    break;
                case 2:
                    showSettings = true;
                    break;
                case 3:
                    the_context->the_layar->HapusSemua();
                    break;
                default:
                    break;
            }
            confirm = false;
        }
    }

    void Draw() override {
        the_context->the_window->windowClear();
        the_context->the_window->windowDraw(sprites[0]);

        if (showSettings) {
            the_context->the_window->windowDraw(settingsOverlay);
            the_context->the_window->windowDraw(settingsPanel);
            if (txtSettingsTitle) the_context->the_window->windowDraw(*txtSettingsTitle);
            if (txtControls) the_context->the_window->windowDraw(*txtControls);
            the_context->the_window->windowDraw(btnToggleMusic);
            if (txtToggleMusic) the_context->the_window->windowDraw(*txtToggleMusic);
            the_context->the_window->windowDraw(btnCloseSettings);
            if (txtCloseSettings) the_context->the_window->windowDraw(*txtCloseSettings);
        }

        the_context->the_window->windowCDisplay();
    }

private:
    void toggleMusic() {
        if (the_context->the_asset->sounds.empty()) return;
        auto& bgm = the_context->the_asset->sounds[0];
        if (bgm->getStatus() == sf::SoundSource::Status::Playing) {
            bgm->pause();
            musicEnabled = false;
            if (txtToggleMusic) txtToggleMusic->setString("MUSIC: OFF");
            btnToggleMusic.setFillColor(sf::Color(110, 110, 110));
        } else {
            bgm->play();
            musicEnabled = true;
            if (txtToggleMusic) txtToggleMusic->setString("MUSIC: ON");
            btnToggleMusic.setFillColor(sf::Color(45, 130, 75));
        }
        if (txtToggleMusic) {
            auto tb = txtToggleMusic->getLocalBounds();
            txtToggleMusic->setOrigin({tb.position.x + tb.size.x / 2.f, tb.position.y + tb.size.y / 2.f});
            txtToggleMusic->setPosition({790.f, 720.f});
        }
    }
};
