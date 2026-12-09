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

#include <iostream>
// #include "test.hpp"

struct Context {
    std::unique_ptr<sf::RenderWindow> the_window;
    std::unique_ptr<Manage_Layar> the_layar;
    std::unique_ptr<Manage_asset> the_asset;
    Context(){
        the_window = std::make_unique<sf::RenderWindow>();
        the_layar = std::make_unique<Manage_Layar>();
        the_asset = std::make_unique<Manage_asset>();
    }
};  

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
    Layar_Bermain(std::shared_ptr<Context> &context):
    the_context(context){
    };
    ~Layar_Bermain(){};

    void Init() override{
        mode_background = 0;
        p1 = 1;
        p2 = 0;
        
        the_context->the_asset->AddTexture(50,"assets/bg/Layar_Bermain.png");

        the_context->the_asset->AddTexture(51,"assets/images/1.png");
        the_context->the_asset->AddTexture(52,"assets/images/2.png");
        the_context->the_asset->AddTexture(53,"assets/images/3.png");
        the_context->the_asset->AddTexture(54,"assets/images/4.png");
        the_context->the_asset->AddTexture(55,"assets/images/5.png");
        the_context->the_asset->AddTexture(56,"assets/images/6.png");
        the_context->the_asset->AddTexture(61,"assets/images/11.png");
        the_context->the_asset->AddTexture(62,"assets/images/12.png");
        the_context->the_asset->AddTexture(63,"assets/images/13.png");
        the_context->the_asset->AddTexture(64,"assets/images/14.png");
        the_context->the_asset->AddTexture(65,"assets/images/15.png");
        the_context->the_asset->AddTexture(66,"assets/images/16.png");

        sf::Sprite sprite1(the_context->the_asset->GetTexture(50));
        sprites.push_back(sprite1);
        sprite1.setTexture(the_context->the_asset->GetTexture(51));
        sprites.push_back(sprite1);
        sprites[1].setTextureRect(sf::IntRect({0,0},{320,80}));
        sprite1.setTexture(the_context->the_asset->GetTexture(61));
        sprites.push_back(sprite1);
        sprites[2].setTextureRect(sf::IntRect({0,0},{320,80}));
        sprites[2].setPosition({1279,819});
        // sprites[2].set;


        if (the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing){
            the_context->the_asset->sounds[0]->stop();
        }
        
        strings.insert(strings.begin(),{"sedang main"});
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
    
    void Process() override ;

    void Update(const sf::Time& deltaTime) override {
        switch (mode_background)
        {
        case 0:
            // untuk kalo mau interaksi dengan bg
            break;
        
        default:
            break;
        }
        switch (p1)
        {
        case 1:
            sprites[1].setTexture(the_context->the_asset->GetTexture(51));
            break;
        case 2:
        sprites[1].setTexture(the_context->the_asset->GetTexture(52));
        break;
        case 3:
        sprites[1].setTexture(the_context->the_asset->GetTexture(53));
        break;
        case 4:
        sprites[1].setTexture(the_context->the_asset->GetTexture(54));
        break;
        case 5:
        sprites[1].setTexture(the_context->the_asset->GetTexture(55));
        break;
        case 6:
        sprites[1].setTexture(the_context->the_asset->GetTexture(56));
        break;
        default:
            break;
        }
        switch (p2)
        {
        case 0:
            /* code */
            break;
        
        default:
            break;
        }
    };
    void Draw() override{
        the_context->the_window->clear();
        for (const auto& thing : sprites) {
            the_context->the_window->draw(thing);
        }
        // for (const auto& thing : texts) {
        //     // std::cout<<thing.getString().toAnsiString()<<"\n";
        //     the_context->the_window->draw(thing);
        // }
        the_context->the_window->display();
    };
};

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


void Layar_Bermain::Process (){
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
                the_context->the_layar->Tambah(std::make_unique<Layar_Menu>(the_context),true);                                                                                                        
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
                p1 = 1;
                break;
            case sf::Keyboard::Scancode::Num2:
                p1 = 2;
                break;
            case sf::Keyboard::Scancode::Num3:
                p1 = 3;
                break;
            case sf::Keyboard::Scancode::Num4:
                p1 = 4;
                break;
            case sf::Keyboard::Scancode::Num5:
                p1 = 5;
                break;
            case sf::Keyboard::Scancode::Num6:
                p1 = 6;
                break;
            default:                                                                                         
                break;                                                                                       
            }                                                                                                
                                                                                                             
                                                                                                             
        }                                                                                                    
                                                                                                             
    }                                                                                                        
}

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

class Game{
public:
    Game(): 
    the_context(std::make_shared<Context>()) {
        the_context->the_window->create(sf::VideoMode({1600,900}),"Top Down Billiard",sf::Style::Close);
        the_context->the_window->setView(sf::View(sf::FloatRect({0.f, 0.f},{1600.f, 900.f})));
        // the_context->the_layar->Tambah(std::make_unique<Layar_Menu>(the_context));
        the_context->the_layar->Tambah(std::make_unique<Layar_Bermain>(the_context));


        // 3.1 newest feature, but we already implemented the old way, sunk cost fallacy
        // the_context->the_window->setFramerateLimit(30);

        the_context->the_asset->AddSoundBuffer(1,"assets/sfx_billiard/bgm_utama.ogg");
        auto sound1 = std::make_shared<sf::Sound>(the_context->the_asset->GetBuffer(1));
        the_context->the_asset->sounds.push_back(sound1);
        the_context->the_asset->sounds[0]->setLooping(true);
        the_context->the_asset->sounds[0]->play(); 

        the_context->the_asset->AddFont(10,"assets/font/ARIAL.TTF");
    }
    void Run(){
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
private:
    std::shared_ptr<Context> the_context;

    // note, const second per frame to make sure game dont update too often -pon
    const sf::Time SPF = sf::seconds(1.f/60.f);
    // for test sake, its 30fps for now, change before present -pon
};

int main (){
    Game game;
    game.Run();
}