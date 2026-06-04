#include "board.h"
#include "TextView.h"
#include "TextController.h"

int main()
{
    MinesweeperBoard board (5, 5, LEVEL::EASY);
    board.debug_display();
    MSBoardTextView view ( board );
    MSTextController ctrl ( board, view );

    ctrl.play();
}