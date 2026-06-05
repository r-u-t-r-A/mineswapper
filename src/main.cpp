#include "board.h"
#include "TextView.h"
#include "TextController.h"
#include "MSSFMLView.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <SFML/Main.hpp>

int main() {
    MinesweeperBoard board(10, 10, LEVEL::EASY);
    //MinesweeperBoard board(20, 20, LEVEL::MEDIUM);
    //MinesweeperBoard board(100, 100, LEVEL::HARD);
   // board.debug_display();
    board.revealField(0, 0);
    board.toggleFlag(10, 00);
    board.debug_display();
    //MSBoardTextView textView(board);
    //MSTextController textController(board, textView);
    MSSFMLView sfmlView(board);

    //textController.play();
    sfmlView.display(false);
    return 0;
}
