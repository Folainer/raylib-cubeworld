#ifndef BLOCK_HPP
#define BLOCK_HPP

#include "raylib.h"
#include "block_type.hpp"
#include "textureManager.hpp"

class Block
{
    private:
    BlockType type;

    public:
    static constexpr int TILE_SIZE = 80;
    Block(BlockType type);

    void draw(Vector2 position);
    static void selectBlock(Vector2 position);
};

#endif