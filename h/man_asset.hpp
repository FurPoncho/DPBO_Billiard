#pragma once
#include <vector>
#include <map>
#include <SFML/Graphics.hpp>
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>





class Manage_asset {
    public:
        std::vector<std::shared_ptr<sf::Sound>> sounds;

        Manage_asset(){}
        ~Manage_asset(){}

        void AddTexture(int id, const std::string &filePath, bool wantRepeated = false){
            auto texture = std::make_unique<sf::Texture>();
            if (texture->loadFromFile(filePath)){
                texture->setRepeated(wantRepeated);
                textures[id]=std::move(texture);
            }
        };
        void AddFont(int id, const std::string &filePath){
            auto font = std::make_unique<sf::Font>();
            if (font->openFromFile(filePath)){
                fonts[id]=std::move(font);
            }
        };
        void AddSoundBuffer(int id,const std::string &filePath){
            auto buffer = std::make_unique<sf::SoundBuffer>();
            if (buffer->loadFromFile(filePath)){
                buffers[id]=std::move(buffer);
            }
        }

        const sf::Texture &GetTexture(int id) const{
            return *(textures.at(id).get());
        };
        const sf::Font &GetFont(int id) const{
            return *(fonts.at(id).get());
        };
        const sf::SoundBuffer &GetBuffer(int id) const{
            return *(buffers.at(id).get());
        };
            
    private:
        std::map<int,std::unique_ptr<sf::Texture>> textures;
        std::map<int,std::unique_ptr<sf::Font>> fonts;
        std::map<int,std::unique_ptr<sf::SoundBuffer>> buffers; 
        
};
