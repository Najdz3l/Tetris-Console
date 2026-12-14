#include <iostream>
#include <chrono>
#include <csignal>

#include "Game.h"
#include "Renderer.h"
#include "Terminal.h"

volatile std::sig_atomic_t interrupted = 0;

void handleSigint(int)
{
    interrupted = 1;
}

int main()
{
    // Ustawienie obsługi sygnału SIGINT (Ctrl+C)
    std::signal(SIGINT, handleSigint);

    bool running = true;
    Terminal terminal;
    Game game;
    Renderer renderer;

    auto lastFall = std::chrono::steady_clock::now();

    while (running && !interrupted && !game.isGameOver())
    {
        std::vector<Action> actions = terminal.poll(16);

        for (const Action &action : actions)
        {
            if (game.isPaused() && action != Action::Pause && action != Action::Quit)
            {
                continue;
            }

            switch (action)
            {
            case Action::Quit:
                running = false;
                break;
            case Action::Left:
                game.moveLeft();
                break;
            case Action::Right:
                game.moveRight();
                break;
            case Action::SoftDrop:
                game.softDrop();
                break;
            case Action::HardDrop:
                game.hardDrop();
                break;
            case Action::Rotate:
                game.rotate();
                break;
            case Action::Pause:
                game.togglePause();
                break;
            default:
                break;
            }

            if (!running || interrupted || game.isGameOver())
            {
                break;
            }
        }

        auto now = std::chrono::steady_clock::now();
        if (game.isPaused())
        {
            lastFall = now;
        }

        if (!game.isGameOver() && std::chrono::duration_cast<std::chrono::milliseconds>(now - lastFall).count() >= game.dropIntervalMs())
        {
            game.tick();
            lastFall = now;
        }

        renderer.draw(game);
    }

    while (game.isGameOver() && running && !interrupted)
    {
        std::vector<Action> actions = terminal.poll(16);
        for (const Action &action : actions)
        {
            if (action == Action::Quit)
            {
                running = false;
                break;
            }
        }
    }

    return 0;
}
