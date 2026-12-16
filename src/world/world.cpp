#include "world.hpp"
#include <cmath>
#include <algorithm>

void World::generate()
{
    const int step = 5;
    int previousHeight = heightRandom(AVERAGE_HEIGHT);
    int nextHeight = heightRandom(previousHeight);

    
    for (int i = 0; i < WORLD_WIDTH; i++)
    {
        Chunk chunk = getChunk((Vector2){(float)i, 0});
        if (i % step == 0)
        {
            previousHeight = nextHeight;
            nextHeight = heightRandom(previousHeight);
        }

        const float progress = (float)(i % step) / step;
        const int surfaceY = (int)std::lround(
            previousHeight + (nextHeight - previousHeight) * progress
        );

        BlockType type;

        for (int y = surfaceY; y < WORLD_HEIGHT; y++)
        {   

            if (y == surfaceY)
            {
                type = BlockType::Grass;
            } else if (y < surfaceY + chunk.DIRT_HEIGHT)
            {
                type = BlockType::Dirt;
            } else {
                type = BlockType::Stone;
            }

            setBlock((Vector2){(float)i, (float)y}, type);
        }
    }
}

int World::heightRandom(int currentHeight)
{
    const double pullToAverage = (AVERAGE_HEIGHT - currentHeight) * 0.05;
    const int height = (int)std::lround(currentHeight + pullToAverage + heightOffset(gen));
    return std::clamp(height, 1, WORLD_HEIGHT - 1);
}

World::World(TextureManager& textureManager, int seed)
: textureManager(textureManager),
  gen(static_cast<std::mt19937::result_type>(seed)),
  heightOffset(0.0, 2.0)
{
    for (int i = 0; i < CHUNK_NUM; i++)
    {
        chunks.push_back((Chunk){});
    }

    generate();
}

Chunk& World::getChunk(Vector2 coords)
{
    return chunks[coords.x / Chunk::CHUNK_WIDTH];
}

BlockType World::getBlock(Vector2 coords)
{
    const int x = static_cast<int>(coords.x);
    const int y = static_cast<int>(coords.y);
    if (x < 0 || x >= WORLD_WIDTH || y < 0 || y >= WORLD_HEIGHT)
    {
        return BlockType::Air;
    }

    return getChunk(coords).getBlock((Vector2){(float)(static_cast<int>(coords.x) % Chunk::CHUNK_WIDTH), coords.y});
}

void World::setBlock(Vector2 coords, BlockType type)
{
    const int x = static_cast<int>(coords.x);
    const int y = static_cast<int>(coords.y);
    if (x < 0 || x >= WORLD_WIDTH || y < 0 || y >= WORLD_HEIGHT)
    {
        return;
    }

    getChunk(coords).setBlock((Vector2){(float)(static_cast<int>(coords.x) % Chunk::CHUNK_WIDTH), coords.y}, type);
}

void World::draw(Camera2D& camera)
{
    Vector2 topLeft = GetScreenToWorld2D((Vector2){0.0f, 0.0f}, camera);
    Vector2 bottomRight = GetScreenToWorld2D((Vector2){(float)GetScreenWidth(), (float)GetScreenHeight()}, camera);

    const float chunkPixelWidth = Chunk::CHUNK_WIDTH * Block::TILE_SIZE;
    int minChunkX = (int)floor(topLeft.x / chunkPixelWidth);
    int maxChunkX = (int)floor(bottomRight.x / chunkPixelWidth);

    for (int chunkX = minChunkX; chunkX <= maxChunkX; chunkX++)
    {
        if (chunkX < 0 || chunkX >= CHUNK_NUM) continue;

        chunks[chunkX].draw(textureManager, chunkX);
    }
}
