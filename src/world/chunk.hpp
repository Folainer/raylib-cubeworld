#ifndef CHUNK_HPP
#define CHUNK_HPP

#include <array>
#include "raylib.h"
#include "block_type.hpp"
#include "textureManager.hpp"
#include "block.hpp"

class Chunk
{ 
    public:
    static constexpr int CHUNK_WIDTH = 16;
    static constexpr int CHUNK_HEIGHT = 200;
    int DIRT_HEIGHT;

    Chunk();

    BlockType getBlock(Vector2 coords) const;
    void setBlock(Vector2 coords, BlockType type);
    void draw(TextureManager& textureManager, int chunkX);

    private:
    std::array<BlockType, CHUNK_WIDTH * CHUNK_HEIGHT> blocks;
};

#endif
