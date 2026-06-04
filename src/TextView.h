#ifndef TEXT_VIEW_H
#define TEXT_VIEW_H

#include "board.h"

class MSBoardTextView 
{
    const MinesweeperBoard& board;
public:
    MSBoardTextView(const MinesweeperBoard& board);
    void display() const;
};    

#endif // TEXT_VIEW_H
