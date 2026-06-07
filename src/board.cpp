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
    currentLevel = level;
    plantMines(level);
    gameState = GameState::RUNNING;
}

bool MinesweeperBoard::isValidPosition(int row, int col) const 
{
    return row >= 0 && row < height && col >= 0 && col < width;
}

int MinesweeperBoard::getWidth() const 
{
    return width;
}

int MinesweeperBoard::getHeight() const 
{
    return height;
}

int MinesweeperBoard::getMineCount() const 
{
    return mineCount;
}

bool MinesweeperBoard::hasWon() const 
{
    return (width * height - mineCount) == revealedFields;
}


int MinesweeperBoard::countMines(int row, int col) const 
{
    //count mines in the 8 surrounding fields
    int count = 0;
    for (int i = -1; i <= 1; ++i) 
    {
        for (int j = -1; j <= 1; ++j) 
        {
            if (i == 0 && j == 0) continue; // Skip the current field
            int newRow = row + i;
            int newCol = col + j;

            if (newRow >= 0 && newRow < height && newCol >= 0 && newCol < width) 
            {
                if (board[newRow][newCol].hasMine) 
                {
                    count++;
                }
            }
        }
    }
    return count;
}

bool MinesweeperBoard::hasFlag(int row, int col) const 
{
    if (isValidPosition(row, col)) 
    {
        if (board[row][col].isRevealed) 
        {
            return false; // Can't have a flag on a revealed field
        } 
        return board[row][col].hasFlag; 
  
    }
    return false; // Out of bounds
    
}

void MinesweeperBoard::toggleFlag(int row, int col) 
{
    if (isValidPosition(row, col) && !board[row][col].isRevealed && getGameState() == GameState::RUNNING)
    {
        board[row][col].hasFlag = !board[row][col].hasFlag;
    }
}

void MinesweeperBoard::revealField(int row, int col) 
{
    if (isValidPosition(row, col) && getGameState() == GameState::RUNNING)
    {
        if (!board[row][col].isRevealed && !board[row][col].hasFlag)
        {
            actionCount++;
            board[row][col].isRevealed = true;
            revealedFields++;
            if (board[row][col].hasMine && actionCount == 1 && currentLevel != LEVEL::DEBUG) 
            {
                //if first move reveals a mine, move the mine to a random location
                MoveMineRandomly(row, col);
                
            }
            if (board[row][col].hasMine) 
            {   
                revealedFields = 0; //prevents displaying won message if user had one empty field to reveal
                gameState = GameState::FINISHED_LOSS;
                
            }
            if (countMines(row, col) == 0) 
            {
                // Recursively reveal surrounding fields if there are no adjacent mines
                for (int i = -1; i <= 1; ++i) 
                {
                    for (int j = -1; j <= 1; ++j) 
                    {
                        if (i == 0 && j == 0) continue; // Skip the current field
                        int newRow = row + i;
                        int newCol = col + j;

                        if (isValidPosition(newRow, newCol)) 
                        {
                            revealField(newRow, newCol);
                        }
                    }
                }
            }
            if (hasWon()) 
            {
                gameState = GameState::FINISHED_WON;
            }

        }
        
    }
}

bool MinesweeperBoard::isRevealed(int row, int col) const 
{
    return board[row][col].isRevealed;
}

GameState MinesweeperBoard::getGameState() const 
{
   return gameState;
}

bool MinesweeperBoard::hasMine(int row, int col) const 
{
    if (isValidPosition(row, col)) 
    {
        return board[row][col].hasMine;
    }
    return false; // Out of bounds
}

char MinesweeperBoard::getFieldInfo(int row, int col) const 
{
    if (!isValidPosition(row, col)) 
    {
        return '#';
    }

    const Field &field = board[row][col];
    if (!field.isRevealed) 
    {
        return field.hasFlag ? 'F' : '_';
    }

    if (field.hasMine) 
    {
        return 'x';
    }

    int adjacentMines = countMines(row, col);
    if (adjacentMines == 0) 
    {
        return ' ';
    }
    return static_cast<char>(adjacentMines + '0'); // Convert count to character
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
    bool debug_flag = false;
    switch (level) 
    {
        case LEVEL::EASY:
    
            mineCount = std::round((width * height) / 10.0); // 10% mines
            debug_flag = false;
            break;
        case LEVEL::MEDIUM:
            mineCount = std::round((width * height) / 5.0); // 20% mines
            debug_flag = false;
            break;
        case LEVEL::HARD:
            mineCount = std::round((width * height) / 3.3333); // 30% mines
            debug_flag = false;
            break;
        case LEVEL::DEBUG:
            mineCount = 0;
            debug_flag = true;
            break;
        default:
            mineCount = 0;
    }
    if (debug_flag)
    {
        for (int i = 0; i < height && i < width; ++i)
        {
            mineCount++;
            board[i][i].hasMine = true; // Diagonal mines
        }
        for (int j = 0; j < width; ++j)
        {
            mineCount++;
            board[0][j].hasMine = true; // Top row mines
        }
        for (int l = 0; l < height; ++l)
        {
            if (l % 2 == 0)
            {
                mineCount++;
                board[l][0].hasMine = true; // Every second column mines
            }
        }
        mineCount -= 2; // the code "places" mine at (0,0) three times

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

void MinesweeperBoard::MoveMineRandomly(int row, int col) 
{
    if (!board[row][col].hasMine) 
    {
        return; // No mine to move
    }

    board[row][col].hasMine = false; // Remove the mine from the current position

    auto randomCoordinate = [](int max) -> int 
    {
        std::random_device rd;  
        std::mt19937 gen(rd()); 
        std::uniform_int_distribution<int> dist(0, max - 1); 
        return dist(gen);
    };

    int newRow, newCol;
    do 
    {
        newRow = randomCoordinate(height);
        newCol = randomCoordinate(width);
    } while (board[newRow][newCol].hasMine || (newRow == row && newCol == col)); // Ensure we don't place a mine on an already mined field or the same field

    board[newRow][newCol].hasMine = true; // Place the mine in the new position
}