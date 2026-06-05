#include "MSSFMLView.h"

MSSFMLView::MSSFMLView(MinesweeperBoard& b) : board(b) 
{
    board = b;
}

const void MSSFMLView::display(const bool& debug) 
{
    sf::RenderWindow window(sf::VideoMode({640, 640}), "Minesweeper");
    window.setFramerateLimit(60);

    float totalWidth = 128.f * board.getWidth();
    float totalHeight = 128.f * board.getHeight();

    // Center the camera dynamically at (totalWidth / 2, totalHeight / 2)
    sf::View view({totalWidth / 2.f, totalHeight / 2.f}, {totalWidth, totalHeight});
    window.setView(view);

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
    while (window.isOpen()) 
    {
        while (const std::optional event = window.pollEvent()) 
        {
            if (event->is<sf::Event::Closed>()) 
            {
                window.close();
            } 
            // Handle window resizing to lock the visual proportions
            else if (const auto* resized = event->getIf<sf::Event::Resized>()) 
            {
                float windowRatio = static_cast<float>(resized->size.x) / static_cast<float>(resized->size.y);
                float viewRatio = board.getWidth() / static_cast<float>(board.getHeight());
                
                float sizeX = 1.f;
                float sizeY = 1.f;
                float posX = 0.f;
                float posY = 0.f;

                if (windowRatio >= viewRatio) 
                {
                    // Window is wider than our target ratio (Pillarbox: black bars on left/right)
                    sizeX = viewRatio / windowRatio;
                    posX = (1.f - sizeX) / 2.f;
                } else 
                {
                    // Window is taller than our target ratio (Letterbox: black bars on top/bottom)
                    sizeY = windowRatio / viewRatio;
                    posY = (1.f - sizeY) / 2.f;
                }

                // Update the view's viewport to maintain the proportion without stretching
                view.setViewport(sf::FloatRect({posX, posY}, {sizeX, sizeY}));
                window.setView(view);
            }
        }

        window.clear(sf::Color::Black);
        
        // Draw the grid based on the current state of the board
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
         
        window.display();
       
    }
 
}
