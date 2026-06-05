#include "MSSFMLView.h"

MSSFMLView::MSSFMLView(MinesweeperBoard& b) : board(b) 
{
    board = b;
}

const void MSSFMLView::display(const bool& debug) 
{
    sf::RenderWindow window(sf::VideoMode({640, 640}), "Minesweeper");
    window.setFramerateLimit(60);

    sf::Font winLossFont("src/assets/villa.ttf"); // Throws sf::Exception if an error occurs
    sf::Text winText(winLossFont, "You Win!", 100);
    sf::Text lossText(winLossFont, "Game Over!", 100);
    winText.setFillColor(sf::Color::Green);
    lossText.setFillColor(sf::Color::Red);
   
    float totalWidth = 128.f * board.getWidth();
    float totalHeight = 128.f * board.getHeight();

    // Center the camera dynamically at (totalWidth / 2, totalHeight / 2)
    sf::View view({totalWidth / 2.f, totalHeight / 2.f}, {totalWidth, totalHeight});
    window.setView(view);
    winText.setPosition({(totalWidth / 2.f) - 250, (totalHeight / 2.f) - 75});
    lossText.setPosition({(totalWidth / 2.f) - 320, (totalHeight / 2.f) - 75});
    
   // Load the textures
    sf::Texture texture;
    if (!texture.loadFromFile("src/assets/mineswaper_assets.png")) 
    {
        std::cerr << "Failed to load the texture!" << std::endl;
        return;
    }

    // Create the sprites for the grid
    std::optional<sf::Sprite> grid[board.getHeight()][board.getWidth()];
    
    //SFML 3 Modern Event Loop
   
        

        window.clear(sf::Color::Black);
        
    
        for (int i = 0; i < board.getHeight(); ++i) 
        {
            for (int j = 0; j < board.getWidth(); ++j) 
            {
                grid[i][j] = sf::Sprite(texture);
                switch (board.getFieldInfo(i, j)) 
                {
                    case 'x':
                        fieldRevealMineTexture;
                        break;
                    case ' ':
                        fieldRevealedTexture;
                        break;
                    case 'F':
                        fieldFlaggedTexture;
                        break;
                    case '1':
                        field1MineTexture;
                        break;
                    case '2':
                        field2MineTexture;
                        break;
                    case '3':
                        field3MineTexture;
                        break;
                    case '4':
                        field4MineTexture;
                        break;
                    case '5':
                        field5MineTexture;
                        break;
                    case '6':
                        field6MineTexture;
                        break;
                    case '7':
                        field7MineTexture;
                        break;
                    case '8':
                        field8MineTexture;
                        break;
                    default:
                        fieldHiddenTexture;
                    
                    if (board.hasMine(i, j) && debug) 
                    {  
                        grid[i][j]->setColor(sf::Color(255, 0, 0)); // Red tint for mines
                    }
                    
                }
                grid[i][j]->setPosition({(j * frameWidth * 1.0f), (i * frameHeight * 1.0f)});
                window.draw(*grid[i][j]);
            }
        
        }
        if (board.getGameState() == GameState::FINISHED_LOSS) 
        {
            window.draw(lossText);
        } 
        else if (board.getGameState() == GameState::FINISHED_WON) 
        {
            window.draw(winText);
        } 
        window.display();
       
    }
 
