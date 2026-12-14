#pragma once

#include <random>

#include "Board.h"
#include "Tetromino.h"

class Game
{
public:
    Game();
    void tick();

    void moveLeft();
    void moveRight();
    void softDrop();
    void hardDrop();
    void rotate();

    const Board &getBoard() const;
    const Tetromino &getCurrentTetromino() const;

private:
    std::mt19937 rng_;
    Board board_;
    Tetromino currentTetromino_;
    Tetromino nextTetromino_;

    Tetromino generateRandomTetromino();

    // Spawnuje nowe Tetromino na planszy oraz losuje kolejne do następnego
    void spawnTetromino();

    // Zamraża aktualne Tetromino na planszy i spawnuje nowe
    void lockAndContinue();
};
