#include "board.h"
#include <cmath>
#include <iostream>
#include <random>

MinesweeperBoard::MinesweeperBoard() 
{
    width = 10;
    height = 10;
    clearBoard();
    board[0][0].hasMine = true;
    board[1][0].isRevealed = true;
    board[0][2].hasFlag = true;
}

MinesweeperBoard::MinesweeperBoard(int width, int height, LEVEL level) 
{
    this->width = width;
    this->height = height;
    clearBoard();
    plantMines(level);
    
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

void MinesweeperBoard::debug_display() const 
{
    for (int i = 0; i < height+1; ++i) 
    {   
        if (i == 0) 
        {
            std::cout << "    ";
        } 
        else 
        {
            if (i < 11) 
            {
                std::cout << " " << i - 1 << "  ";
            } 
            else 
            {
                std::cout << i - 1 << "  ";
            }
        }

        
        for (int j = 0; j < width; ++j) 
        {   
            if (i == 0) 
            {
                if (j < 10) 
                {
                    std::cout << "  " << j << "  ";
                } 
                else 
                {
                    std::cout << " " << j << "  ";
                }
                
                continue;
            }
            else {
                std::cout << "[";
                if (board[i-1][j].hasMine) 
                {
                    std::cout << "M";
                } else 
                {
                    std::cout << ".";
                }
                if (board[i-1][j].isRevealed) 
                {
                    std::cout << "R";
                } else 
                {
                    std::cout << ".";
                }
                if (board[i-1][j].hasFlag) 
                {
                    std::cout << "F";
                } else 
                {
                    std::cout << ".";
                }
                std::cout << "]";
        
            }
        }
        std::cout << std::endl;
    }
}

void MinesweeperBoard::plantMines(LEVEL level) 
{
    int mineCount;
    bool debug_flag = false;
    switch (level) 
    {
        case LEVEL::EASY:
    
            mineCount = std::round((width * height) / 10.0); // 10% mines
            std::cout << "Planting " << mineCount << " mines for EASY level." << std::endl;
            debug_flag = false;
            break;
        case LEVEL::MEDIUM:
            mineCount = std::round((width * height) / 5.0); // 20% mines
            std::cout << "Planting " << mineCount << " mines for MEDIUM level." << std::endl;
            debug_flag = false;
            break;
        case LEVEL::HARD:
            mineCount = std::round((width * height) / 3.3333); // 30% mines
            std::cout << "Planting " << mineCount << " mines for HARD level." << std::endl;
            debug_flag = false;
            break;
        case LEVEL::DEBUG:
            mineCount = 0;
            debug_flag = true;
            std::cout << "DEBUG level selected. Custom pattern" << std::endl;
            break;
        default:
            mineCount = 0;
    }
    if (debug_flag)
    {
       for (int i = 0; i < height && i < width; ++i)
       {
        board[i][i].hasMine = true; // Diagonal mines
       }
       for (int j = 0; j < width; ++j)
       {
        board[0][j].hasMine = true; // Top row mines
       }
       for (int l = 0; l < height; ++l)
       {
         if (l % 2 == 0)
         {
            board[l][0].hasMine = true; // Every second column mines
         }
       }
    } 
    else 
    {
        auto randomCoordinate = [](int max) -> int 
        {
        std::random_device rd;  
        std::mt19937 gen(rd()); 
        std::uniform_int_distribution<int> dist(0, max - 1); 
        return dist(gen);
        };

        for (int i = 0; i < mineCount; ++i) 
        {
            int x, y;
            do 
            {
                x = randomCoordinate(height);
                y = randomCoordinate(width);
            } while (board[x][y].hasMine); // Ensure we don't place a mine on an already mined field

            board[x][y].hasMine = true;
        }           
    }
    
}