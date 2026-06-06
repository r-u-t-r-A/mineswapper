#include "MSSFMLView.h"

MSSFMLView::MSSFMLView(MinesweeperBoard& b) : board(b) 
{

    float totalWidth = 128.f * board.getWidth();
    float totalHeight = 128.f * board.getHeight();
   
    window.create(sf::VideoMode({640, 640}), "Minesweeper");
    window.setFramerateLimit(60);
    if (!winLossFont.openFromFile("/home/ruter/Documents/mineswaper/src/assets/villa.ttf")) {
        std::cerr << "Failed to load font!\n";
    }
    //prepare texts
    winText.emplace(winLossFont, "You Win!", 100);
    lossText.emplace(winLossFont, "Game Over!", 100);
    winText->setFillColor(sf::Color::Green);
    lossText->setFillColor(sf::Color::Red);
   
    // Center the camera and set view port size
    underView.setSize({totalWidth, totalHeight});
    underView.setCenter({totalWidth / 2.f, totalHeight / 2.f});
    window.setView(underView);
    //center win and fail text
    winText->setPosition({(totalWidth / 2.f) - 250, (totalHeight / 2.f) - 75});
    lossText->setPosition({(totalWidth / 2.f) - 320, (totalHeight / 2.f) - 75});
    
    //Load the textures
    if (!fieldTexture.loadFromFile("/home/ruter/Documents/mineswaper/src/assets/mineswaper_assets.png")) 
    {
        std::cerr << "Failed to load the texture!" << std::endl;
        return;
    }
}

sf::RenderWindow& MSSFMLView::getWindow() {
    return window;
}

sf::View& MSSFMLView::getViewPort() {
    return underView;
}

const void MSSFMLView::display(const bool debug) 
{
    // Create the sprites for the grid
    std::optional<sf::Sprite> grid[board.getHeight()][board.getWidth()];
    
    window.clear(sf::Color::Black);
        
        for (int i = 0; i < board.getHeight(); ++i) 
        {
            for (int j = 0; j < board.getWidth(); ++j) 
            {
                grid[i][j] = sf::Sprite(fieldTexture);
                char info = board.getFieldInfo(i, j);
                int textureIndex = 0; 
                switch (info) {
                    case '_': textureIndex = 0; break;  // Hidden
                    case ' ': textureIndex = 1; break;  // Revealed (empty)
                    case '1': textureIndex = 2; break;  // Revealed with mines around
                    case '2': textureIndex = 3; break;
                    case '3': textureIndex = 4; break;
                    case '4': textureIndex = 5; break;
                    case '5': textureIndex = 6; break;
                    case '6': textureIndex = 7; break;
                    case '7': textureIndex = 8; break;
                    case '8': textureIndex = 9; break;
                    case 'F': textureIndex = 10; break; // Flagged
                    case 'x': textureIndex = 11; break; // Revealed Mine
                    default: textureIndex = 0; break;
                }

                if (board.hasMine(i, j) && debug) 
                {  
                    grid[i][j]->setColor(sf::Color(255, 0, 0)); // Red tint for mines
                }
                grid[i][j]->setTextureRect(sf::IntRect({textureIndex * frameWidth, 0}, {frameWidth, frameHeight}));
                grid[i][j]->setPosition({(j * frameWidth * 1.0f), (i * frameHeight * 1.0f)});
                window.draw(*grid[i][j]);
            }
        
        }

    if (board.getGameState() == GameState::FINISHED_LOSS) 
    {
        window.draw(*lossText);
    } 
    else if (board.getGameState() == GameState::FINISHED_WON) 
    {
        window.draw(*winText);
    } 
    window.display();
        
}

