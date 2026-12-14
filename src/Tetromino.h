#pragma once

#include <array>

enum class Type
{
    I,
    O,
    T,
    S,
    Z,
    J,
    L
};

struct Cell
{
    int x;
    int y;
};

class Tetromino
{
private:
    Type type_;
    int rotation_; // 0-3
    int x_;
    int y_;

public:
    Tetromino(Type type);

    Type getType() const;

    // Zwraca tablicę komórek Tetromino w aktualnej rotacji i pozycji
    std::array<Cell, 4> cells() const;

    // Zwraca nowy Tetromino obrócony o 90 stopni w prawo
    Tetromino rotated() const;

    // Zwraca nowy Tetromino przesunięty o dx i dy
    Tetromino moved(int dx, int dy) const;
};
