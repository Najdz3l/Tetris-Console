#include <iostream>

#include "Game.h"
#include "Renderer.h"
#include "Terminal.h"

void actionName(Action action)
{
    switch (action)
    {
    case Action::Left:
        std::cout << "Left" << std::endl;
        break;
    case Action::Right:
        std::cout << "Right" << std::endl;
        break;
    case Action::Rotate:
        std::cout << "Rotate" << std::endl;
        break;
    case Action::SoftDrop:
        std::cout << "SoftDrop" << std::endl;
        break;
    case Action::HardDrop:
        std::cout << "HardDrop" << std::endl;
        break;
    case Action::Pause:
        std::cout << "Pause" << std::endl;
        break;
    case Action::Quit:
        std::cout << "Quit" << std::endl;
        break;
    default:
        break;
    }
}

int main()
{
    bool running = true;
    Terminal terminal;

    while (running)
    {
        std::vector<Action> actions = terminal.poll(16);

        for (const Action &action : actions)
        {
            actionName(action);

            if (action == Action::Quit)
            {
                running = false;
                break;
            }
        }

        // Game game;
        // Renderer renderer;
        // renderer.draw(game);
    }

    return 0;
}
