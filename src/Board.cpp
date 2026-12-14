#include "Board.h"

int Board::cell(int x, int y) const
{
    return grid_[y][x];
}

bool Board::fits(const Tetromino &tetromino) const
{
    for (const Cell &cell : tetromino.cells())
    {
        if (cell.x < 0 || cell.x >= kWidth || cell.y >= kHeight)
        {
            return false;
        }

        // Pola nad planszą (y < 0) są dozwolone i nie istnieją w grid_
        // więc siatkę sprawdzamy tylko dla y >= 0
        if (cell.y >= 0 && grid_[cell.y][cell.x] != 0)
        {
            return false;
        }
    }
    return true;
}

void Board::lock(const Tetromino &tetromino)
{
    for (const Cell &cell : tetromino.cells())
    {
        // pola nad planszą (y < 0) nie mają miejsca w grid_, więc je pomijamy
        if (cell.y >= 0)
        {
            grid_[cell.y][cell.x] = static_cast<int>(tetromino.getType()) + 1; // +1, bo 0 oznacza puste pole
        }
    }
}
