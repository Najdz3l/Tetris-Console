#include "./Game.h"

#include <algorithm>

namespace
{
    constexpr int kLinesScores[5] = {0, 40, 100, 300, 1200};
}

Game::Game()
    : rng_(std::random_device{}()),
      board_(),
      currentTetromino_(generateRandomTetromino()),
      nextTetromino_(generateRandomTetromino()),
      score_(0),
      lines_(0),
      level_(1),
      gameOver_(false),
      paused_(false)
{
}

void Game::tick()
{
    const Tetromino copy = currentTetromino_.moved(0, 1);
    if (board_.fits(copy))
    {
        currentTetromino_ = copy;
    }
    else
    {
        lockAndContinue();
    }
}

void Game::moveLeft()
{
    const Tetromino copy = currentTetromino_.moved(-1, 0);
    if (board_.fits(copy))
    {
        currentTetromino_ = copy;
    }
}

void Game::moveRight()
{
    const Tetromino copy = currentTetromino_.moved(1, 0);
    if (board_.fits(copy))
    {
        currentTetromino_ = copy;
    }
}

void Game::softDrop()
{
    const Tetromino copy = currentTetromino_.moved(0, 1);
    if (board_.fits(copy))
    {
        currentTetromino_ = copy;
        score_ += 1;
    }
}

void Game::hardDrop()
{
    Tetromino copy = currentTetromino_;
    while (board_.fits(copy.moved(0, 1)))
    {
        copy = copy.moved(0, 1);
        score_ += 2;
    }
    currentTetromino_ = copy;
    lockAndContinue();
}

void Game::rotate()
{
    const Tetromino copy = currentTetromino_.rotated();

    for (int dx : {0, -1, 1, -2, 2})
    {
        const Tetromino shifted = copy.moved(dx, 0);
        if (board_.fits(shifted))
        {
            currentTetromino_ = shifted;
            return;
        }
    }
}

const Board &Game::getBoard() const
{
    return board_;
}

const Tetromino &Game::getCurrentTetromino() const
{
    return currentTetromino_;
}

Tetromino Game::generateRandomTetromino()
{
    std::uniform_int_distribution<int> dist(0, 6);
    const int random = dist(rng_);
    const Type randomType = static_cast<Type>(random);
    return Tetromino(randomType);
}

void Game::spawnTetromino()
{
    currentTetromino_ = nextTetromino_;
    if (!board_.fits(currentTetromino_))
    {
        gameOver_ = true;
    }
    nextTetromino_ = generateRandomTetromino();
}

void Game::lockAndContinue()
{
    board_.lock(currentTetromino_);
    int linesCleared = board_.clearLines();
    updateScore(linesCleared);
    spawnTetromino();
}

int Game::getScore() const
{
    return score_;
}

int Game::getLines() const
{
    return lines_;
}

int Game::getLevel() const
{
    return level_;
}

bool Game::isGameOver() const
{
    return gameOver_;
}

void Game::updateScore(int n)
{
    score_ += kLinesScores[n] * level_;
    lines_ += n;

    level_ = lines_ / 10 + 1;
}

int Game::dropIntervalMs() const
{
    return std::max(100, 500 - 40 * (level_ - 1));
}

Tetromino Game::getGhostTetromino() const
{
    Tetromino ghost = currentTetromino_;
    while (board_.fits(ghost.moved(0, 1)))
    {
        ghost = ghost.moved(0, 1);
    }
    return ghost;
}

void Game::togglePause()
{
    paused_ = !paused_;
}

bool Game::isPaused() const
{
    return paused_;
}
