#include "Terminal.h"

#include <unistd.h>
#include <termios.h>
#include <poll.h>
#include <cstdio>

Terminal::Terminal()
{
    // Pobiera obecne ustawienia terminala do zmiennej originalTermios
    tcgetattr(STDIN_FILENO, &originalTermios_);

    // Tworzenie kopii ustawień terminala
    termios rawTermios = originalTermios_;

    // Wyłączenie 'enter' i 'echo' w terminalu
    rawTermios.c_lflag &= ~(ECHO | ICANON);

    tcsetattr(STDIN_FILENO, TCSANOW, &rawTermios);
}

Terminal::~Terminal()
{
    // Przywraca oryginalne ustawienia terminala
    tcsetattr(STDIN_FILENO, TCSANOW, &originalTermios_);
}

std::vector<Action> Terminal::poll(int timeoutMs)
{
    std::vector<Action> actions;

    pollfd keyboard{};
    keyboard.fd = STDIN_FILENO;
    keyboard.events = POLLIN;

    int result = ::poll(&keyboard, 1, timeoutMs);

    if (result == 0)
    {
        return actions; // Timeout, brak akcji
    }

    if (result > 0 && (keyboard.revents & POLLIN))
    {
        char buffer[64];
        ssize_t count = read(STDIN_FILENO, buffer, sizeof(buffer));
        for (ssize_t i = 0; i < count; ++i)
        {
            if (buffer[i] == '\033')
            {
                break; // strzałki wysyłają ESC [ A..D, ignorujemy całą sekwencję
            }

            std::optional<Action> action = charToAction(buffer[i]);
            if (action.has_value())
            {
                actions.push_back(action.value());
            }
        }
    }
    else if (result < 0)
    {
        // Błąd podczas odczytu z terminala
        perror("poll");
    }

    return actions;
}