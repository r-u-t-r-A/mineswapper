#include "board.h"

int main()
{
    MinesweeperBoard board(10, 10, LEVEL::DEBUG);
    //MinesweeperBoard board;
    board.debug_display();
    return 0;
}
