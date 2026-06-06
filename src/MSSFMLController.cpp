#include "MSSFMLController.h"

MSSFMLController::MSSFMLController(MinesweeperBoard& b, MSSFMLView& v) :board(b), view(v) 
{
//constructor
}

void MSSFMLController::play(bool debug) 
{
    sf::RenderWindow& window = view.getWindow();
    sf::View& underView = view.getView();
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
                underView.setViewport(sf::FloatRect({posX, posY}, {sizeX, sizeY}));
                window.setView(underView);
            } 
            else if (const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>()) 
            {
                if (mouseEvent->button == sf::Mouse::Button::Left) 
                {
                    
                    //Get the physical pixel coordinates of the mouse on the window screen
                    sf::Vector2i pixelPos = sf::Mouse::getPosition(window);

                    // Convert those screen pixels into your game's world coordinates
                    sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos);

                    // Calculate which grid index those coordinates belong to
                    int clickedCol = static_cast<int>(worldPos.x / view.frameWidth);
                    int clickedRow = static_cast<int>(worldPos.y / view.frameHeight);

                    // Safety check: Make sure they actually clicked inside the board area
                    // (and not in the black bars off to the side)
                    if (clickedCol >= 0 && clickedCol < board.getWidth() && clickedRow >= 0 && clickedRow < board.getHeight()) 
                    {
                        std::cout << "Left clicked tile at Row: " << clickedRow << ", Col: " << clickedCol << "\n";
                        board.revealField(clickedRow, clickedCol);
                        
                    }
                }
                // Handle right clicks for flags
                else if (mouseEvent->button == sf::Mouse::Button::Right) 
                {
                    sf::Vector2f worldPos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    int clickedCol = static_cast<int>(worldPos.x / view.frameWidth);
                    int clickedRow = static_cast<int>(worldPos.y / view.frameHeight);

                    if (clickedCol >= 0 && clickedCol < board.getWidth() && clickedRow >= 0 && clickedRow < board.getHeight()) 
                    {
                        std::cout << "Right clicked tile at Row: " << clickedRow << ", Col: " << clickedCol << "\n";
                        board.toggleFlag(clickedRow, clickedCol);
                    }
                }
            }

        }
        view.display(debug);
    }
}