#ifndef BOARD_H
#define BOARD_H 

#include <vector>
#include <string>   

enum class LEVEL 
{
    EASY,
    MEDIUM,
    HARD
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
public:
    MinesweeperBoard();
};

#endif // BOARD_H