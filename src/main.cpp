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
    bool running = true;
    Terminal terminal;
    Game game;
    Renderer renderer;

    auto lastFall = std::chrono::steady_clock::now();

    while (running && !interrupted)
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

        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastFall).count() >= 500)
        {
            game.tick();
            lastFall = now;
        }

        renderer.draw(game);
    }

    return 0;
}
