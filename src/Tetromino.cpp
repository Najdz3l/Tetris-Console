#include "Tetromino.h"

namespace
{
    constexpr Cell kShapes[7][4][4] = {
        // I
        {
            {{0, 1}, {1, 1}, {2, 1}, {3, 1}}, // Rotacja 0
            {{2, 0}, {2, 1}, {2, 2}, {2, 3}}, // Rotacja 90
            {{3, 2}, {2, 2}, {1, 2}, {0, 2}}, // Rotacja 180
            {{1, 0}, {1, 1}, {1, 2}, {1, 3}}  // Rotacja 270
        },
        // O
        {
            {{1, 0}, {2, 0}, {1, 1}, {2, 1}}, // Rotacja 0
            {{1, 0}, {2, 0}, {1, 1}, {2, 1}}, // Rotacja 90
            {{1, 0}, {2, 0}, {1, 1}, {2, 1}}, // Rotacja 180
            {{1, 0}, {2, 0}, {1, 1}, {2, 1}}  // Rotacja 270
        },
        // T
        {
            {{1, 0}, {0, 1}, {1, 1}, {2, 1}}, // Rotacja 0
            {{1, 0}, {1, 1}, {1, 2}, {2, 1}}, // Rotacja 90
            {{0, 1}, {1, 1}, {2, 1}, {1, 2}}, // Rotacja 180
            {{0, 1}, {1, 0}, {1, 1}, {1, 2}}  // Rotacja 270
        },
        // S
        {
            {{0, 1}, {1, 0}, {1, 1}, {2, 0}}, // Rotacja 0
            {{1, 0}, {1, 1}, {2, 1}, {2, 2}}, // Rotacja 90
            {{0, 2}, {1, 2}, {1, 1}, {2, 1}}, // Rotacja 180
            {{0, 0}, {0, 1}, {1, 1}, {1, 2}}  // Rotacja 270
        },
        // Z
        {
            {{0, 0}, {1, 0}, {1, 1}, {2, 1}}, // Rotacja 0
            {{2, 0}, {1, 1}, {2, 1}, {1, 2}}, // Rotacja 90
            {{0, 1}, {1, 1}, {1, 2}, {2, 2}}, // Rotacja 180
            {{1, 0}, {1, 1}, {0, 1}, {0, 2}}  // Rotacja 270
        },
        // J
        {
            {{0, 0}, {0, 1}, {1, 1}, {2, 1}}, // Rotacja 0
            {{2, 0}, {1, 0}, {1, 1}, {1, 2}}, // Rotacja 90
            {{0, 1}, {1, 1}, {2, 1}, {2, 2}}, // Rotacja 180
            {{1, 0}, {1, 1}, {1, 2}, {0, 2}}  // Rotacja 270
        },
        // L
        {
            {{2, 0}, {2, 1}, {1, 1}, {0, 1}}, // Rotacja 0
            {{1, 0}, {1, 1}, {1, 2}, {2, 2}}, // Rotacja 90
            {{0, 2}, {0, 1}, {1, 1}, {2, 1}}, // Rotacja 180
            {{0, 0}, {1, 0}, {1, 1}, {1, 2}}  // Rotacja 270
        },
    };
}

Tetromino::Tetromino(Type type) : type_(type), rotation_(0), x_(3), y_(0) {}

Type Tetromino::getType() const
{
    return type_;
}

std::array<Cell, 4> Tetromino::cells() const
{
    std::array<Cell, 4> result;
    for (int i = 0; i < 4; ++i)
    {
        Cell cell = kShapes[static_cast<int>(type_)][rotation_][i];
        result[i] = {x_ + cell.x, y_ + cell.y};
    }

    return result;
}

Tetromino Tetromino::moved(int dx, int dy) const
{
    Tetromino copy = *this;
    copy.x_ = copy.x_ + dx;
    copy.y_ = copy.y_ + dy;

    return copy;
}

Tetromino Tetromino::rotated() const
{
    Tetromino copy = *this;
    copy.rotation_ = (copy.rotation_ + 1) % 4;

    return copy;
}
