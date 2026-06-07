#ifndef ARG_PARS_H
#define ARG_PARS_H

#include "board.h"
#include "TextView.h"
#include "TextController.h"
#include "MSSFMLView.h"
#include "MSSFMLController.h"
#include <string>

class ArgumentParser 
{
    int board_width = 10;
    int board_height = 10;
    LEVEL gamelevel = LEVEL::EASY;
    bool debug = false;
    bool gui = true;
    void printHelp();
public:
    ArgumentParser();
    void parseArguments(int count, char* arguments[]);
    void run();
};

#endif