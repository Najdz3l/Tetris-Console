#pragma once

#include <vector>
#include <optional>

#ifdef _WIN32
#include <windows.h>
#else
#include <termios.h>
#endif

enum class Action
{
    Left,
    Right,
    Rotate,
    SoftDrop,
    HardDrop,
    Pause,
    Quit,
};

inline std::optional<Action> charToAction(char c)
{
    switch (c)
    {
    case 'a':
    case 'A':
        return Action::Left;
    case 'd':
    case 'D':
        return Action::Right;
    case 'w':
    case 'W':
        return Action::Rotate;
    case 's':
    case 'S':
        return Action::SoftDrop;
    case ' ':
        return Action::HardDrop;
    case 'p':
    case 'P':
        return Action::Pause;
    case 'q':
    case 'Q':
        return Action::Quit;
    default:
        return std::nullopt;
    }
}

class Terminal
{
private:
#ifdef _WIN32
    DWORD originalConsoleMode_;
#else
    termios originalTermios_;
#endif

public:
    // Zmienia ustawienia terminala
    Terminal();

    // Przywraca ustawienia terminala
    ~Terminal();

    std::vector<Action> poll(int timeoutMs);
};
