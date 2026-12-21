#pragma once
#include <vector>
#include <map>
#include <memory>
#include <string>

#include <SFML/Graphics.hpp>
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Audio/Listener.hpp>

#include <iostream>



class Manage_asset {
    public:
        std::vector<std::shared_ptr<sf::Sound>> sounds;

        Manage_asset(){mute = false; volume = 100.f;}
        ~Manage_asset(){}

        void AddTexture(int id, const std::string &filePath, bool wantRepeated = false){
            auto texture = std::make_unique<sf::Texture>();
            if (texture->loadFromFile(filePath)){
                texture->setRepeated(wantRepeated);
                texture->setSmooth(true); //just so its the same as mufty's code
                textures[id]=std::move(texture);
            } else std::cout<< "failed to load texture from : " <<filePath<<"\n"; 
        };
        void AddFont(int id, const std::string &filePath){
            auto font = std::make_unique<sf::Font>();
            if (font->openFromFile(filePath)){
                fonts[id]=std::move(font);
            }else std::cout<< "failed to load font from : " <<filePath<<"\n"; 
        };
        void AddSoundBuffer(int id,const std::string &filePath){
            auto buffer = std::make_unique<sf::SoundBuffer>();
            if (buffer->loadFromFile(filePath)){
                buffers[id]=std::move(buffer);
            }else std::cout<< "failed to load soundbuffer from : " <<filePath<<"\n"; 
        }

        const sf::Texture &GetTexture(int id) const{
            if(sf::Texture* tex = textures.at(id).get())
                return *tex;
            else
                throw std::runtime_error("Texture not found for id: " + std::to_string(id));
            // return *(textures.at(id).get());
        };
        const sf::Font &GetFont(int id) const{
            if(sf::Font* font = fonts.at(id).get())
                return *font;
            else
                throw std::runtime_error("Font not found for id: " + std::to_string(id));
            // return *(fonts.at(id).get());
        };
        const sf::SoundBuffer &GetBuffer(int id) const{
            if(sf::SoundBuffer* buffer = buffers.at(id).get())
                return *buffer;
            else
                throw std::runtime_error("SoundBuffer not found for id: " + std::to_string(id));
            // return *(buffers.at(id).get());
        };
        
        void SetVolume(float new_vol){
            volume = new_vol;
            if (!mute) sf::Listener::setGlobalVolume(new_vol);
        }
        float GetVolume() {
            return volume;
        }
        void SetMute(){
            mute = !mute;
            if (mute) sf::Listener::setGlobalVolume(0.f);
            else sf::Listener::setGlobalVolume(volume);
        }
        bool GetMute(){
            return mute;
        }
    private:
        std::map<int,std::unique_ptr<sf::Texture>> textures;
        std::map<int,std::unique_ptr<sf::Font>> fonts;
        std::map<int,std::unique_ptr<sf::SoundBuffer>> buffers; 

        bool mute;
        float volume;
        
};
