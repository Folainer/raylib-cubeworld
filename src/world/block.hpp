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
    Block(BlockType type);
    
    void draw(TextureManager& manager, Vector2 position);
};

#endif