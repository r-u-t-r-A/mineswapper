#include "argumentsParser.h"

ArgumentParser::ArgumentParser() 
{

}

void ArgumentParser::parseArguments(int count, char* arguments[]) 
{ 
    for (int i = 0; i < count; i++) 
    {
        std::string arg = std::string(arguments[i]); 
        if (arg == "--help")
        {
           printHelp();
        }
        if (arg == "--no-gui") 
        {
            gui = false;
        } 
        if (arg == "--width" && std::stoi(arguments[i + 1]) < 100 && std::stoi(arguments[i + 1]) >= 5) 
        {
            board_width = std::stoi(arguments[i + 1]);
        } 
        if (arg == "--height" && std::stoi(arguments[i + 1]) < 100 && std::stoi(arguments[i + 1]) >= 5) 
        {
            board_height = std::stoi(arguments[i + 1]);
        }
        if (arg == "--debug") 
        {
            debug = true;
        }
        if (arg == "--easy") 
        {
            gamelevel = LEVEL::EASY;
        }
        if (arg == "--medium") 
        {
            gamelevel = LEVEL::MEDIUM;
        }
        if (arg == "--hard") 
        {
            gamelevel = LEVEL::HARD;
        }
        if (arg == "--level-debug") 
        {
            gamelevel = LEVEL::DEBUG;
        }
    }
}

void ArgumentParser::printHelp() 
{
    std::cout << "Mineswepeer by Artur Kuc" << std::endl;
    std::cout << "Command line arguments:" << std::endl;
    std::cout << "1. --help - display this message" << std::endl;
    std::cout << "2. --no-gui - runs the game in cli mode" << std::endl;
    std::cout << "3. --width WIDTH - define a custom width of the grid(range: 5 - 100)" << std::endl;
    std::cout << "4. --height HEIGHT - define a custm height of the grid(range: 5 - 100)" << std::endl;
    std::cout << "5. --easy - sets easy game level" << std::endl;
    std::cout << "6. --medium - sets medium game level" << std::endl;
    std::cout << "7. --hard - sets hard game level" << std::endl;
    std::cout << "8. --level-debug - sets game level to debug" << std::endl;
    std::cout << "9. --debug - enables debug displays" << std::endl;

}

void ArgumentParser::run() 
{
    MinesweeperBoard board(board_width, board_height, gamelevel);

    if (gui) 
    {
        MSSFMLView view(board);
        MSSFMLController ctrl(board, view);
        ctrl.play(debug);
    } 
    else 
    { 
        if (debug) board.debug_display();
        MSBoardTextView view(board);
        MSTextController ctrl(board, view);
        ctrl.play();
    }


}
