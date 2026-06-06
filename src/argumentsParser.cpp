#include "argumentsParser.h"

ArgumentParser::ArgumentParser() 
{

}

void ArgumentParser::parseArguments(int count, char* arguments[]) 
{ 
    for (int i = 0; i < count; i++) {
        std::string arg = std::string(arguments[i]); 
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

    }
}

void ArgumentParser::run() {
    MinesweeperBoard board(board_width, board_height, gamelevel);

    if (gui) {
        MSSFMLView view(board);
        MSSFMLController ctrl(board, view);
        ctrl.play(debug);
    } else { 
        MSBoardTextView view(board);
        MSTextController ctrl(board, view);
        ctrl.play();
    }


}
