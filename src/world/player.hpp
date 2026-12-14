#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "raylib.h"
#include "world.hpp"
#include "block.hpp"

class Player
{
    public:
    Vector2 coords = {World::WORLD_WIDTH / 2 * Block::TILE_SIZE, World::WORLD_HEIGHT / 2 * Block::TILE_SIZE};
    Vector2 size = {80.0f, 160.0f};

};

#endif