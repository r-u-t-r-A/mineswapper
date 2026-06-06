#ifndef MSSFMLCONTROLLER_H
#define MSSFMLCONTROLLER_H
#include "board.h"
#include "MSSFMLView.h"

class MSSFMLController 
{
    MinesweeperBoard& board;
    MSSFMLView& view;

    public:

    MSSFMLController(MinesweeperBoard& board, MSSFMLView& view);
    void play(bool debug);
};

#endif