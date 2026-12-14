#pragma once

#include "Tetromino.h"

class Board
{
public:
    static constexpr int kWidth = 10;
    static constexpr int kHeight = 20;

    // Sprawdza czy Tetromino mieści się w planszy i nie koliduje z innymi klockami
    bool fits(const Tetromino &tetromino) const;

    // Wpisuje Tetromino na stałe do planszy
    void lock(const Tetromino &tetromino);

    // Zwraca co leży w danym polu planszy (0 = puste, 1 = zajęte)
    int cell(int x, int y) const;

private:
    int grid_[Board::kHeight][Board::kWidth] = {{0}};
};
