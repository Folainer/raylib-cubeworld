#include "world.hpp"
#include "cmath"
#include "algorithm"

World::World(TextureManager& textureManager)
: textureManager(textureManager)
{
    for (int i = 0; i < CHUNK_NUM; i++)
    {
        chunks.push_back((Chunk){});
    }

    setBlock((Vector2){WORLD_WIDTH / 2, WORLD_HEIGHT / 2}, BlockType::Grass);
    setBlock((Vector2){WORLD_WIDTH / 2, WORLD_HEIGHT / 2 + 1}, BlockType::Dirt);
}

Chunk& World::getChunk(Vector2 coords)
{
    return chunks[coords.x / Chunk::CHUNK_WIDTH];
}

BlockType World::getBlock(Vector2 coords)
{
    return getChunk(coords).getBlock((Vector2){(float)(static_cast<int>(coords.x) % Chunk::CHUNK_WIDTH), coords.y});
}

void World::setBlock(Vector2 coords, BlockType type)
{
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
