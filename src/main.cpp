#include "board.h"
#include "TextView.h"
#include "TextController.h"
#include "MSSFMLView.h"
#include <SFML/Main.hpp>
#include "MSSFMLController.h"

int main() 
{
    MinesweeperBoard board(10, 10, LEVEL::EASY);
    MSSFMLView view(board);
    MSSFMLController ctrl(board, view);
    ctrl.play(false);
    return 0;  
}
