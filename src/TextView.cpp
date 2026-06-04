#include "TextView.h"

MSBoardTextView::MSBoardTextView(const MinesweeperBoard& board) : board(board) {}

void MSBoardTextView::display() const 
{
    std::cout << "\n";
    std::cout << "  ";
    for (int col = 0; col < board.getWidth(); ++col) {
        std::cout << "  " << col;
    }
    std::cout << "\n";

    for (int row = 0; row < board.getHeight(); ++row) {
        std::cout << " " << row;
        for (int col = 0; col < board.getWidth(); ++col) {
            char info = board.getFieldInfo(row, col);
            std::cout << "[" << info << "]";
        }
        std::cout << "\n";
    }
    std::cout << "\n";\
}