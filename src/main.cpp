#include "board.h"
#include "TextView.h"

int main()
{
    MinesweeperBoard board(20, 10, LEVEL::EASY);
  
    MSBoardTextView view(board);
    view.display();
    board.revealField(0,5);
    view.display();
    
}
