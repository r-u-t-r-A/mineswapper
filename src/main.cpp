#include "board.h"
#include "TextView.h"
#include "TextController.h"

int main()
{
    MinesweeperBoard board (10, 10, LEVEL::EASY);
    MSBoardTextView view ( board );
    MSTextController ctrl ( board, view );

    ctrl.play();
}