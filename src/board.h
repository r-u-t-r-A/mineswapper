#ifndef BOARD_H
#define BOARD_H 

#include <vector>
#include <string>   
#include <iostream>

enum class LEVEL 
{
    EASY,
    MEDIUM,
    HARD,
    DEBUG
};

struct Field
{
    bool hasMine;
    bool hasFlag;
    bool isRevealed;
};

class MinesweeperBoard 
{
    int width;
    int height;
    Field board[100][100];
    void clearBoard();
    void plantMines(LEVEL level);
public:
    MinesweeperBoard();
    MinesweeperBoard(int width, int height, LEVEL level);
    void debug_display() const;
};

#endif // BOARD_H