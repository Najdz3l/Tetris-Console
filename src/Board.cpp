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

int Board::clearLines()
{
    int linesCleared = 0;

    for (int y = kHeight - 1; y >= 0; --y)
    {
        bool fullLine = true;
        for (int x = 0; x < kWidth; ++x)
        {
            if (grid_[y][x] == 0)
            {
                fullLine = false;
                break;
            }
        }

        if (fullLine)
        {
            ++linesCleared;

            // Przesuwamy wszystkie linie powyżej w dół
            for (int yy = y; yy > 0; --yy)
            {
                for (int x = 0; x < kWidth; ++x)
                {
                    grid_[yy][x] = grid_[yy - 1][x];
                }
            }

            // Czyszczenie górnej linii
            for (int x = 0; x < kWidth; ++x)
            {
                grid_[0][x] = 0;
            }

            // Ponieważ przesunęliśmy linie w dół, sprawdzamy tę samą linię ponownie
            ++y;
        }
    }

    return linesCleared;
}
