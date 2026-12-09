#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include <stack>
#include <vector>
#include <string>
#include <optional>

#include <h/layar.hpp>
#include <h/man_layar.hpp>
#include <h/man_asset.hpp>
#include <h/Game.hpp>

#include <iostream>
// #include "test.hpp"


class Layar_Setup : public Layar {
    private:
    std::shared_ptr<Context> the_context;
    std::vector<sf::Text> texts;
    std::vector<std::string> strings;
    std::vector<sf::Sprite> sprites;

    public:
    Layar_Setup(std::shared_ptr<Context> &context):
    the_context(context){
    };
    ~Layar_Setup(){};

    void Init() override{
        // imports
        the_context->the_asset->AddTexture(30,"assets/bg/Layar_setup.png");
        sf::Sprite sprite1(the_context->the_asset->GetTexture(30));
        sprites.push_back(sprite1);
        
        strings.insert(strings.begin(),{"placeholder"});
        for (int i=0; i < strings.size();i++){
            sf::Text& ref = texts.emplace_back(the_context->the_asset->GetFont(10),strings[i],14);
            ref.setFillColor(sf::Color::Blue);
        }

        // always follow, size, origin, position 
        texts[0].setCharacterSize(180);
        // center that bitch
        texts[0].setOrigin({texts[0].getLocalBounds().size.x/2,texts[0].getLocalBounds().size.y/2});
        texts[0].setPosition({800,250});
        texts[0].setRotation(sf::degrees(-10));    
    };
    
    void Process() override;

    void Update(const sf::Time& deltaTime) override {
        
    };
    void Draw() override{
        the_context->the_window->clear();
        for (const auto& thing : sprites) {
            the_context->the_window->draw(thing);
        }
        for (const auto& thing : texts) {
            the_context->the_window->draw(thing);
        }
        the_context->the_window->display();
    };
};

// Layar Pengaturan dan layar Pause blm kelar
class Layar_Pengaturan : public Layar {
    private:
    std::shared_ptr<Context> the_context;
    std::vector<sf::Text> texts;
    std::vector<std::string> strings;
    std::vector<sf::Sprite> sprites;

    public:
    Layar_Pengaturan(std::shared_ptr<Context> &context):
    
    the_context(context){
    };
    ~Layar_Pengaturan(){};

    void Init() override{

    };
    void Process() override;

    void Update(const sf::Time& deltaTime) override {

    };
    void Draw() override{
        
    };
};
class Layar_Pause : public Layar {
    private:
    std::shared_ptr<Context> the_context;
    std::vector<sf::Text> texts;
    std::vector<std::string> strings;
    std::vector<sf::Sprite> sprites;

    public:
    Layar_Pause(std::shared_ptr<Context> &context):
    the_context(context){
    };
    ~Layar_Pause(){};

    void Init() override{
    };
    
    void Process() override;

    void Update(const sf::Time& deltaTime) override { 
    
    };

    void Draw() override{

    };
};

class Layar_Menu : public Layar {
    private:
    int mode_layar;   
    std::shared_ptr<Context> the_context;
    std::vector<sf::Text> texts;
    std::vector<std::string> strings;
    std::vector<sf::Sprite> sprites;

    public:
    Layar_Menu(std::shared_ptr<Context> &context):
    the_context(context){
    };
    ~Layar_Menu(){};

    void Init() override{
        mode_layar = 0;
        the_context->the_asset->AddTexture(10,"assets/bg/Layar_Menu_default.png");
        the_context->the_asset->AddTexture(11,"assets/bg/Layar_Menu_1.png");
        the_context->the_asset->AddTexture(12,"assets/bg/Layar_Menu_2.png");
        the_context->the_asset->AddTexture(13,"assets/bg/Layar_Menu_3.png");
        
        sf::Sprite sprite1(the_context->the_asset->GetTexture(10));
        sprites.push_back(sprite1);
        sprite1.setTexture(the_context->the_asset->GetTexture(11));
        sprites.push_back(sprite1);
        sprite1.setTexture(the_context->the_asset->GetTexture(12));
        sprites.push_back(sprite1);
        sprite1.setTexture(the_context->the_asset->GetTexture(13));
        sprites.push_back(sprite1);
               
        if (!(the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing)){
            the_context->the_asset->sounds[0]->play();
        }
        
        
        strings.insert(strings.begin(),{"Top Down Billiard","Mulai Permainan", "Pengaturan"});
        for (int i=0; i < strings.size();i++){
            sf::Text& ref = texts.emplace_back(the_context->the_asset->GetFont(10),strings[i],14);
            ref.setFillColor(sf::Color::Blue);
        }

        // always follow, size, origin, position 
        texts[0].setCharacterSize(180);
        // center that bitch
        texts[0].setOrigin({texts[0].getLocalBounds().size.x/2,texts[0].getLocalBounds().size.y/2});
        texts[0].setPosition({800,250});
        texts[0].setRotation(sf::degrees(-10));
        
        // center that bitch
        texts[1].setCharacterSize(80);
        texts[1].setOrigin({texts[1].getLocalBounds().size.x/2,texts[1].getLocalBounds().size.y/2});
        texts[1].setPosition({800,450});
        
        // center that bitch
        texts[2].setCharacterSize(80);
        texts[2].setOrigin({texts[2].getLocalBounds().size.x/2,texts[2].getLocalBounds().size.y/2});
        texts[2].setPosition({800,580});
        


    };
    
    void Process() override;
    void Update(const sf::Time& deltaTime) override {
        
    };
    void Draw() override{
        the_context->the_window->clear();

        the_context->the_window->draw(sprites[mode_layar]);
        // for (const auto& thing : texts) {
        //     the_context->the_window->draw(thing);
        // }
        the_context->the_window->display();
    };
};


void Layar_Setup::Process (){
    while (const std::optional event = the_context->the_window->pollEvent()){                                
        if (event->is<sf::Event::Closed>()){                                                                 
        the_context->the_layar->HapusSemua();                                                                
        }                                                                                                    
        else if (const auto* terpencet = event->getIf<sf::Event::KeyPressed>()){                             
            std::cout<<"terpencet: "<<sf::Keyboard::getDescription(terpencet->scancode).toAnsiString()<<"\n";
            // check the scancodes                                                                           
            switch (terpencet->scancode)                                                                     
            {                                                                                                
            case sf::Keyboard::Scancode::Enter:                                                              
                std::cout<<"yuk main";                                                                           
                the_context->the_layar->Tambah(std::make_unique<Layar_Bermain>(the_context),true);               
                break;                                                                                                             
            default:                                                                                         
                break;                                                                                       
            }                                                                                                
                                                                                                             
                                                                                                             
        }                                                                                                    
                                                                                                             
    }                                                                                                        
}

void Layar_Pengaturan::Process (){
    while (const std::optional event = the_context->the_window->pollEvent()){                                
        if (event->is<sf::Event::Closed>()){                                                                 
        the_context->the_layar->HapusSemua();                                                                
        }                                                                                                    
        else if (const auto* terpencet = event->getIf<sf::Event::KeyPressed>()){                             
            std::cout<<"terpencet: "<<sf::Keyboard::getDescription(terpencet->scancode).toAnsiString()<<"\n";
            // check the scancodes                                                                           
            switch (terpencet->scancode)                                                                     
            {                                                                                                
            case sf::Keyboard::Scancode::Enter:                                                              
            std::cout<<"yuk main";                                                                           
            the_context->the_layar->Tambah(std::make_unique<Layar_Bermain>(the_context),true);               
                                                                                                             
                break;                                                                                       
                                                                                                             
            // case sf::Keyboard::Scancode::P:                                                               
            //     if (sounds[0].getStatus() == sf::SoundSource::Status::Playing)                            
            //     {                                                                                         
            //         sounds[0].pause();                                                                    
            //     }                                                                                         
            //     else {                                                                                    
            //         sounds[0].play();                                                                     
            //     }                                                                                         
                                                                                                             
            default:                                                                                         
                break;                                                                                       
            }                                                                                                
                                                                                                             
                                                                                                             
        }                                                                                                    
                                                                                                             
    }                                                                                                        
}

void Layar_Pause::Process (){
    while (const std::optional event = the_context->the_window->pollEvent()){                                
        if (event->is<sf::Event::Closed>()){                                                                 
        the_context->the_layar->HapusSemua();                                                                
        }                                                                                                    
        else if (const auto* terpencet = event->getIf<sf::Event::KeyPressed>()){                             
            std::cout<<"terpencet: "<<sf::Keyboard::getDescription(terpencet->scancode).toAnsiString()<<"\n";
            // check the scancodes                                                                           
            switch (terpencet->scancode)                                                                     
            {                                                                                                
            case sf::Keyboard::Scancode::Enter:                                                              
            std::cout<<"yuk main";                                                                           
            the_context->the_layar->Tambah(std::make_unique<Layar_Bermain>(the_context),true);               
                                                                                                             
                break;                                                                                       
                                                                                                             
            // case sf::Keyboard::Scancode::P:                                                               
            //     if (sounds[0].getStatus() == sf::SoundSource::Status::Playing)                            
            //     {                                                                                         
            //         sounds[0].pause();                                                                    
            //     }                                                                                         
            //     else {                                                                                    
            //         sounds[0].play();                                                                     
            //     }                                                                                         
                                                                                                             
            default:                                                                                         
                break;                                                                                       
            }                                                                                                
                                                                                                             
                                                                                                             
        }                                                                                                    
                                                                                                             
    }                                                                                                        
}

void Layar_Menu::Process (){
    while (const std::optional event = the_context->the_window->pollEvent()){
        if (event->is<sf::Event::Closed>()){
        the_context->the_layar->HapusSemua();
        }
        else if (const auto* terpencet = event->getIf<sf::Event::KeyPressed>()){
            std::cout<<"terpencet: "<<sf::Keyboard::getDescription(terpencet->scancode).toAnsiString()<<"\n";
            // check the scancodes
            switch (terpencet->scancode)
            {
            case sf::Keyboard::Scancode::Enter:
                the_context->the_layar->Tambah(std::make_unique<Layar_Setup>(the_context),true);
                break;
            case sf::Keyboard::Scancode::P:
                if (the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing)
                {
                    the_context->the_asset->sounds[0]->pause();
                }
                else {
                    the_context->the_asset->sounds[0]->play();
                }
                break;
            case sf::Keyboard::Scancode::Num1:
                std::cout<<"Hover: Bermain\n";
                mode_layar = 1;
                break;
            case sf::Keyboard::Scancode::Num2:
                std::cout<<"Hover: Pengaturan\n";
                mode_layar = 2;
                break;
            case sf::Keyboard::Scancode::Num3:
                std::cout<<"Hover: Keluar\n";
                mode_layar = 3;
                break;
            case sf::Keyboard::Scancode::Num0:
                std::cout<<"Hover: None\n";
                mode_layar = 0;
                break;
            default:
                break;
            }            
        }  
        
        // else if (const auto* terklik = event->getIf<sf::Event::MouseButtonPressed>()){
        // }
    }                                                                                           
}

int main (){
    Game game;
    game.Run();
}