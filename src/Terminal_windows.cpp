#include "Terminal.h"

#include <conio.h>
#include <chrono>
#include <thread>

Terminal::Terminal()
{
    // "uchwyt" do ekranu konsoli, czyli którą konsolę ustawiamy
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);

    // Zapamiętuje obecne ustawienia, żeby je potem przywrócić
    GetConsoleMode(output, &originalConsoleMode_);

    // Stare ustawienia plus obsługa kodów ANSI
    SetConsoleMode(output, originalConsoleMode_ | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

Terminal::~Terminal()
{
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleMode(output, originalConsoleMode_);
}

std::vector<Action> Terminal::poll(int timeoutMs)
{
    std::vector<Action> actions;

    // _kbhit() nie czeka, więc sprawdzamy co 1 ms, aż minie limit czasu
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeoutMs);
    while (!_kbhit() && std::chrono::steady_clock::now() < deadline)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    while (_kbhit())
    {
        int key = _getch();

        if (key == 0 || key == 224)
        {
            _getch(); // strzałki i klawisze specjalne mają drugi bajt, odrzucamy go
            continue;
        }

        std::optional<Action> action = charToAction(static_cast<char>(key));
        if (action.has_value())
        {
            actions.push_back(action.value());
        }
    }

    return actions;
}
