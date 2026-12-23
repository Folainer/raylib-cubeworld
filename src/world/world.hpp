#ifndef WORLD_HPP
#define WORLD_HPP

#include <vector>
#include <random>
#include "raylib.h"
#include "chunk.hpp"
#include "textureManager.hpp"

class World
{
    private:
    std::vector<Chunk> chunks;
    TextureManager& textureManager;
    std::mt19937 gen;
    std::normal_distribution<double> heightOffset;

    void generate();
    void generateTree(Vector2 coords);
    int heightRandom(int currentHeight);

    public:
    static constexpr int CHUNK_NUM = 2000;
    static constexpr int WORLD_WIDTH = CHUNK_NUM * Chunk::CHUNK_WIDTH;
    static constexpr int WORLD_HEIGHT = Chunk::CHUNK_HEIGHT;
    static constexpr int AVERAGE_HEIGHT = WORLD_HEIGHT / 2;

    World(TextureManager& textureManager, int seed = std::random_device{}());

    Chunk& getChunk(Vector2);
    BlockType getBlock(Vector2);
    void setBlock(Vector2, BlockType type);

    void draw(Camera2D& camera);
};

#endif
