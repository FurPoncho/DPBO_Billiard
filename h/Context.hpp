#pragma once
#include <memory>
#include <h/man_window.hpp>
#include <h/man_asset.hpp>
#include <h/man_layar.hpp>

struct Context{
    std::unique_ptr<Manage_Window> the_window;
    std::unique_ptr<Manage_Layar> the_layar;
    std::unique_ptr<Manage_asset> the_asset;
    Context(){
        the_window = std::make_unique<Manage_Window>();
        the_layar = std::make_unique<Manage_Layar>();
        the_asset = std::make_unique<Manage_asset>();
    }
};  