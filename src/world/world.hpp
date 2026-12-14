#ifndef WORLD_HPP
#define WORLD_HPP

#include <vector>
#include "raylib.h"
#include "chunk.hpp"
#include "textureManager.hpp"

class World
{
    private:
    std::vector<Chunk> chunks;
    TextureManager& textureManager;

    public:
    static constexpr int CHUNK_NUM = 2000;
    static constexpr int WORLD_WIDTH = CHUNK_NUM * Chunk::CHUNK_WIDTH;
    static constexpr int WORLD_HEIGHT = Chunk::CHUNK_HEIGHT;

    World(TextureManager& textureManager);

    Chunk& getChunk(Vector2);
    BlockType getBlock(Vector2);
    void setBlock(Vector2, BlockType type);

    void draw(Camera2D& camera);
};

#endif