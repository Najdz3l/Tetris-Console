#include "Renderer.h"

#include <iostream>
#include <string>

#include "Board.h"

namespace
{
    const std::string kClearScreen = "\033[2J";
    const std::string kHideCursor = "\033[?25l";
    const std::string kShowCursor = "\033[?25h";
    const std::string kMoveCursorToTopLeft = "\033[H";
}

Renderer::Renderer()
{
    // czyści ekran i chowa kursor
    std::cout << kClearScreen << kHideCursor;
}

Renderer::~Renderer()
{
    // Pokazuje z powrotem kursor
    std::cout << kShowCursor << std::flush;
}

void Renderer::draw(const Game &game)
{
    const Board &board = game.getBoard();
    const auto cells = game.getCurrentTetromino().cells();

    // każde pole to 2 znaki, żeby plansza nie była spłaszczona
    static const std::string border = "+" + std::string(Board::kWidth * 2, '-') + "+\n";

    std::string frame = kMoveCursorToTopLeft + border;
    for (int y = 0; y < Board::kHeight; ++y)
    {
        frame += '|';
        for (int x = 0; x < Board::kWidth; ++x)
        {
            bool isFilled = board.cell(x, y) != 0;
            for (const Cell &cell : cells)
            {
                if (cell.x == x && cell.y == y)
                {
                    isFilled = true;
                    break;
                }
            }

            frame += isFilled ? "[]" : " .";
        }
        frame += "|\n";
    }
    frame += border;

    const int score = game.getScore();
    const int lines = game.getLines();
    const int level = game.getLevel();
    frame +=
        "Score: " + std::to_string(score) + "\n" +
        "Lines: " + std::to_string(lines) + "\n" +
        "Level: " + std::to_string(level) + "\n";

    if (game.isGameOver())
    {
        frame +=
            std::string("\nGAME OVER\n") +
            std::string("Press 'Q' to quit\n");
    }

    std::cout << frame << std::flush;
}
