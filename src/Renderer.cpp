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
    const std::string kClearBelow = "\033[J";

    const std::string kColors[7] = {
        "\033[36m",      // Błękitny (I)
        "\033[33m",      // Żółty (O)
        "\033[35m",      // Fioletowy (T)
        "\033[32m",      // Zielony (S)
        "\033[31m",      // Czerwony (Z)
        "\033[34m",      // Niebieski (J)
        "\033[38;5;208m" // Pomarańczowy (L)
    };
    const std::string kResetColor = "\033[0m";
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
    const auto ghostCells = game.getGhostTetromino().cells();

    // każde pole to 2 znaki, żeby plansza nie była spłaszczona
    static const std::string border = "+" + std::string(Board::kWidth * 2, '-') + "+\n";

    std::string frame = kMoveCursorToTopLeft + border;
    for (int y = 0; y < Board::kHeight; ++y)
    {
        frame += '|';
        for (int x = 0; x < Board::kWidth; ++x)
        {
            int value = board.cell(x, y);
            for (const Cell &cell : cells)
            {
                if (cell.x == x && cell.y == y)
                {
                    value = static_cast<int>(game.getCurrentTetromino().getType()) + 1;
                    break;
                }
            }

            if (value == 0)
            {
                bool isGhost = false;

                for (const Cell &cell : ghostCells)
                {
                    if (cell.x == x && cell.y == y)
                    {
                        isGhost = true;
                        break;
                    }
                }

                frame += isGhost ? "::" : " .";
            }
            else
            {
                frame += kColors[value - 1] + "[]" + kResetColor;
            }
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

    if (game.isPaused())
    {
        frame += std::string("\nPAUSED\n") +
                 std::string("Press 'P' to resume\n");
    }

    if (game.isGameOver())
    {
        frame +=
            std::string("\nGAME OVER\n") +
            std::string("Press 'Q' to quit\n");
    }

    frame += kClearBelow;

    std::cout << frame << std::flush;
}
