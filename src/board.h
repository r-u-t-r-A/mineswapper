#ifndef BOARD_H
#define BOARD_H 

#include <vector>
#include <string>   
#include <iostream>

enum LEVEL 
{
    EASY,
    MEDIUM,
    HARD,
    DEBUG
};

enum GameState
{
    RUNNING,
    FINISHED_WON,
    FINISHED_LOSS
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
    void MoveMineRandomly(int row, int col);
    int mineCount;
    GameState gameState;
    int actionCount = 0;
    LEVEL currentLevel;
    int revealedFields = 0;

public:

    MinesweeperBoard();
    MinesweeperBoard(int width, int height, LEVEL level);
    
    int getWidth() const;
    int getHeight() const;
    int getMineCount() const;
    int countMines(int row, int col) const;
    bool hasFlag(int row, int col) const;
    bool hasMine(int row, int col) const; 
    void toggleFlag(int row, int col);
    void revealField(int row, int col);
    bool isRevealed(int row, int col) const;
    bool hasWon() const;

    GameState getGameState() const;
    
    char getFieldInfo(int row, int col) const;

    bool isValidPosition(int row, int col) const; 
    
    void debug_display() const;
};

#endif // BOARD_H