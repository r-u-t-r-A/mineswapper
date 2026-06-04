#include "TextController.h"
#include <iostream>

MSTextController::MSTextController(MinesweeperBoard& board, MSBoardTextView& view)
    : board(board), view(view) {}

void MSTextController::play()
{
    std::cout << "\n=== Minesweeper Game ===\n";
    std::cout << "Game started with " << board.getWidth() << "x" << board.getHeight()
              << " board and " << board.getMineCount() << " mines.\n";

    view.display();

    while (board.getGameState() == GameState::RUNNING) {
        int row, col;
        char action;

        std::cout << "Enter row: ";
        std::cin >> row;
        std::cout << "Enter column: ";
        std::cin >> col;
        std::cout << "Action - (R)eveal or (F)lag: ";
        std::cin >> action;

        processInput(row, col, action);
        view.display();

        if (board.getGameState() == GameState::FINISHED_WON) {
            std::cout << "Congratulations! You won!\n";
        } else if (board.getGameState() == GameState::FINISHED_LOSS) {
            std::cout << "Game Over! You hit a mine!\n";
        }
    }
}

void MSTextController::processInput(int row, int col, char action)
{
    if (!board.isValidPosition(row, col)) {
        std::cout << "Invalid position!\n";
        return;
    }

    if (action == 'R' || action == 'r') {
        board.revealField(row, col);
    } else if (action == 'F' || action == 'f') {
        board.toggleFlag(row, col);
    } else {
        std::cout << "Invalid action! Use 'R' for reveal or 'F' for flag.\n";
    }
}
