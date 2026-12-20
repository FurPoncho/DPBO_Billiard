#pragma once
#include <memory>

struct Urus{
    std::unique_ptr<std::vector<Bola>> the_balls;

    Urus(){
        the_balls = std::make_unique<std::vector<Bola>>();
    }
}