#ifndef TEXT_CONTROLLER_H
#define TEXT_CONTROLLER_H
#include "TextView.h"

class MSTextController
{
    MinesweeperBoard& board;
    MSBoardTextView& view;
    void processInput(int row, int col, char action);
public:
    MSTextController(MinesweeperBoard& board, MSBoardTextView& view);
    void play();
};

#endif // TEXT_CONTROLLER_H