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

    int getScore() const;
    int getLines() const;
    int getLevel() const;
    bool isGameOver() const;

    int dropIntervalMs() const;

    Tetromino getGhostTetromino() const;

    void togglePause();
    bool isPaused() const;

    const Board &getBoard() const;
    const Tetromino &getCurrentTetromino() const;

private:
    std::mt19937 rng_;
    Board board_;
    Tetromino currentTetromino_;
    Tetromino nextTetromino_;
    int score_;
    int lines_;
    int level_;
    bool gameOver_;
    bool paused_;

    Tetromino generateRandomTetromino();

    // Spawnuje nowe Tetromino na planszy oraz losuje kolejne do następnego
    void spawnTetromino();

    // Zamraża aktualne Tetromino na planszy i spawnuje nowe
    void lockAndContinue();

    void updateScore(int n);
};
