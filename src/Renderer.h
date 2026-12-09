#pragma once

#include "Game.h"

class Renderer
{
public:
    Renderer();
    ~Renderer();
    void draw(const Game& game);
};
