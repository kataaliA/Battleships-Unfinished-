#include "Move.h"

Move::Move(int r, char c) : row(r), col(c) {}

int Move::getIndex() const 
{
    // Convert row and col to a 1-D array index
    // Assuming 'A' corresponds to 0, 'B' corresponds to 1, and so on
    int rowIndex = row - 'A';
    int colIndex = col - '1';
    return rowIndex * Board::BOARD_SIZE + colIndex;
}