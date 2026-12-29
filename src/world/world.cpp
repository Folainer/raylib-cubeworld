#include "world.hpp"
#include <cmath>
#include <algorithm>
#include "../utilities/random.hpp"
#include "../core/global.hpp"

void World::generate()
{
    const int step = 5;
    int previousHeight = heightRandom(AVERAGE_HEIGHT);
    int nextHeight = heightRandom(previousHeight);
    int prevoiusTreeX = 0;

    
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

        if (random() < 0.075f && prevoiusTreeX + 5 < i)
        {
            generateTree((Vector2){(float)i, (float)surfaceY - 1.0f});
            prevoiusTreeX = i;
        }
    }
}

void World::generateTree(Vector2 coords)
{
    const int disp = (random() > 0.5f) ? 1 : 0;  

    for (int i = coords.x - 2; i <= coords.x + 2; i++)
    {
        BlockType type = BlockType::Leaves;
        setBlock((Vector2){(float)i, (float)coords.y - 2 - disp}, type);
        setBlock((Vector2){(float)i, (float)coords.y - 3 - disp}, type);
    }

    for (int i = coords.x - 1; i <= coords.x + 1; i++)
    {
        BlockType type = BlockType::Leaves;
        setBlock((Vector2){(float)i, (float)coords.y - 4 - disp}, type);
        setBlock((Vector2){(float)i, (float)coords.y - 5 - disp}, type);
    }

    for (int j = coords.y; j > coords.y - 2 - disp; j--)
    {
        BlockType type = BlockType::Oak;
        setBlock((Vector2){coords.x, (float)j}, type);
    }
}

int World::heightRandom(int currentHeight)
{
    const double pullToAverage = (AVERAGE_HEIGHT - currentHeight) * 0.05;
    const int height = (int)std::lround(currentHeight + pullToAverage + heightOffset(gen));
    return std::clamp(height, 1, WORLD_HEIGHT - 1);
}

World::World(int seed)
: gen(static_cast<std::mt19937::result_type>(seed)),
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

bool World::isSelectable(Vector2 cursorPosition)
{
    float distance = Vector2Distance(cursorPosition, Vector2Add(player.coords, Vector2Scale(player.size, 0.5f)));

    if (handDistanse >= distance)
    {
        return true;
    }
    return false;
}

void World::select(Vector2 cursorPosition)
{
    if (isSelectable(cursorPosition))
    {
        Block::selectBlock(cursorPosition);
    }
}

void World::destroy(Vector2 cursorPosition)
{
    if (isSelectable(cursorPosition))
    {
        Vector2 blockPosition = {
            std::floor(cursorPosition.x / Block::TILE_SIZE),
            std::floor(cursorPosition.y / Block::TILE_SIZE)
        };
        setBlock(blockPosition, BlockType::Air);
    }
}
