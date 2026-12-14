// #include <h/Layar_Bermain.hpp>

// Layar_Bermain::Layar_Bermain (std::shared_ptr<Context> &context): the_context(context){}
// Layar_Bermain::~Layar_Bermain(){}

// void Layar_Bermain::Init() 
// {
//     mode_background = 0;
//     p1 = 1;
//     p2 = 0;
    
//     the_context->the_asset->AddTexture(50,"assets/bg/Layar_Bermain.png");

//     the_context->the_asset->AddTexture(51,"assets/images/1.png");
//     the_context->the_asset->AddTexture(52,"assets/images/2.png");
//     the_context->the_asset->AddTexture(53,"assets/images/3.png");
//     the_context->the_asset->AddTexture(54,"assets/images/4.png");
//     the_context->the_asset->AddTexture(55,"assets/images/5.png");
//     the_context->the_asset->AddTexture(56,"assets/images/6.png");
//     the_context->the_asset->AddTexture(61,"assets/images/11.png");
//     the_context->the_asset->AddTexture(62,"assets/images/12.png");
//     the_context->the_asset->AddTexture(63,"assets/images/13.png");
//     the_context->the_asset->AddTexture(64,"assets/images/14.png");
//     the_context->the_asset->AddTexture(65,"assets/images/15.png");
//     the_context->the_asset->AddTexture(66,"assets/images/16.png");

//     the_context->the_asset->AddTexture(71,"assets/images/table.png");
//     the_context->the_asset->AddTexture(71,"assets/images/table.png");
//     the_context->the_asset->AddTexture(71,"assets/images/table.png");
    
//     sf::Sprite sprite1(the_context->the_asset->GetTexture(50));
//     sprites.push_back(sprite1);
//     sprite1.setTexture(the_context->the_asset->GetTexture(51));
//     sprites.push_back(sprite1);
//     sprites[1].setTextureRect(sf::IntRect({0,0},{320,80}));
//     sprite1.setTexture(the_context->the_asset->GetTexture(61));
//     sprites.push_back(sprite1);
//     sprites[2].setTextureRect(sf::IntRect({0,0},{320,80}));
//     sprites[2].setPosition({1279,819});
//     // sprites[2].set;
    
    
//     if (the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing){
//         the_context->the_asset->sounds[0]->stop();
//     }
    
//     strings.insert(strings.begin(),{"sedang main"});
//     for (int i=0; i < strings.size();i++){
//         sf::Text& ref = texts.emplace_back(the_context->the_asset->GetFont(10),strings[i],14);
//         ref.setFillColor(sf::Color::Blue);
//     }
    
//     // always follow, size, origin, position 
//     texts[0].setCharacterSize(180);
//     // center that bitch
//     texts[0].setOrigin({texts[0].getLocalBounds().size.x/2,texts[0].getLocalBounds().size.y/2});
//     texts[0].setPosition({800,250});
//     texts[0].setRotation(sf::degrees(-10)); 
// }

// void Layar_Bermain::Process()
// {
//     while (const std::optional event = the_context->the_window->pollEvent()){                                
//         if (event->is<sf::Event::Closed>()){                                                                 
//         the_context->the_layar->HapusSemua();                                                                
//         }                                                                                                    
//         else if (const auto* terpencet = event->getIf<sf::Event::KeyPressed>()){                             
//             std::cout<<"terpencet: "<<sf::Keyboard::getDescription(terpencet->scancode).toAnsiString()<<"\n";
//             // check the scancodes                                                                           
//             switch (terpencet->scancode)                                                                     
//             {                                                                                                
//             // case sf::Keyboard::Scancode::Enter:                                                              
//             //     the_context->the_layar->Tambah(std::make_unique<Layar_Menu>(the_context),true);                                                                                                        
//             //     break;                                                                                   
//             case sf::Keyboard::Scancode::P:
//                 if (the_context->the_asset->sounds[0]->getStatus() == sf::SoundSource::Status::Playing)
//                 {
//                     the_context->the_asset->sounds[0]->pause();
//                 }
//                 else {
//                     the_context->the_asset->sounds[0]->play();
//                 }
//                 break;     
//             case sf::Keyboard::Scancode::Num1:
//                 p1 = 1;
//                 break;
//             case sf::Keyboard::Scancode::Num2:
//                 p1 = 2;
//                 break;
//             case sf::Keyboard::Scancode::Num3:
//                 p1 = 3;
//                 break;
//             case sf::Keyboard::Scancode::Num4:
//                 p1 = 4;
//                 break;
//             case sf::Keyboard::Scancode::Num5:
//                 p1 = 5;
//                 break;
//             case sf::Keyboard::Scancode::Num6:
//                 p1 = 6;
//                 break;
//             default:                                                                                         
//                 break;                                                                                       
//             }                                                                                                
                                                                                                             
                                                                                                             
//         }                                                                                                    
                                                                                                             
//     }                
// }


// void Layar_Bermain::Update(const sf::Time& deltaTime)
// {
//     switch (mode_background)
//         {
//         case 0:
//             // untuk kalo mau interaksi dengan bg
//             break;
        
//         default:
//             break;
//         }
//         switch (p1)
//         {
//         case 1:
//             sprites[1].setTexture(the_context->the_asset->GetTexture(51));
//             break;
//         case 2:
//         sprites[1].setTexture(the_context->the_asset->GetTexture(52));
//         break;
//         case 3:
//         sprites[1].setTexture(the_context->the_asset->GetTexture(53));
//         break;
//         case 4:
//         sprites[1].setTexture(the_context->the_asset->GetTexture(54));
//         break;
//         case 5:
//         sprites[1].setTexture(the_context->the_asset->GetTexture(55));
//         break;
//         case 6:
//         sprites[1].setTexture(the_context->the_asset->GetTexture(56));
//         break;
//         default:
//             break;
//         }
//         switch (p2)
//         {
//         case 0:
//             /* code */
//             break;
        
//         default:
//             break;
//         }
// }

// void Layar_Bermain::Draw()
// {
//     the_context->the_window->clear();
//     for (const auto& thing : sprites) {
//         the_context->the_window->draw(thing);
//     }
//     // for (const auto& thing : texts) {
//     //     // std::cout<<thing.getString().toAnsiString()<<"\n";
//     //     the_context->the_window->draw(thing);
//     // }
//     the_context->the_window->display();
// }
