#ifndef MSSFMLVIEW_H
#define MSSFMLVIEW_H

#include <SFML/Graphics.hpp>
#include "board.h"

class MSSFMLView
{
    MinesweeperBoard& board;
    sf::RenderWindow window;
    sf::View underView;
    sf::Texture fieldTexture;
    sf::Font winLossFont;
    
    // Using optional to create the Text when its called later
    std::optional<sf::Text> winText;  
    std::optional<sf::Text> lossText;

    public:
        MSSFMLView(MinesweeperBoard& b);
        const void display(const bool debug);
        sf::RenderWindow& getWindow(); 
        sf::View& getViewPort();
        const int frameWidth = 128;
        const int frameHeight = 128;
        
};

#endif // MSSFMLVIEW_H