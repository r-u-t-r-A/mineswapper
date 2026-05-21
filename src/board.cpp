#include "board.h"

MinesweeperBoard::MinesweeperBoard() 
{
    width = 10;
    height = 10;
    clearBoard();
    board[0][0].hasMine = true;
    board[1][0].isRevealed = true;
    board[0][0].hasFlag = true;
}


void MinesweeperBoard::clearBoard() 
{
    for (int i = 0; i < height; ++i) 
    {
        for (int j = 0; j < width; ++j) 
        {
            board[i][j].hasMine = false;
            board[i][j].hasFlag = false;
            board[i][j].isRevealed = false;
        }
    }
}
