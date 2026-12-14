#include "./Game.h"

Game::Game()
    : rng_(std::random_device{}()),
      board_(),
      currentTetromino_(generateRandomTetromino()),
      nextTetromino_(generateRandomTetromino())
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
    nextTetromino_ = generateRandomTetromino();
}

void Game::lockAndContinue()
{
    board_.lock(currentTetromino_);
    spawnTetromino();
}
