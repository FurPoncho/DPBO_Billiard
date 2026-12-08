#pragma once 
#include <SFML/System/Time.hpp>


class Layar {
    public:
    Layar (){};
    virtual ~Layar (){};
    
    virtual void Init () = 0;
    virtual void Process () = 0;
    // rename to SPF later for consistency
    virtual void Update (const sf::Time& deltaTime) = 0;
    virtual void Draw () = 0;
    
    virtual void Pause (){};
    virtual void Start (){};
};