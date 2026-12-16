#include "chunk.hpp"
#include <cmath>
#include "../utilities/random.hpp"

Chunk::Chunk()
{
    blocks.fill(BlockType::Air);
    DIRT_HEIGHT = static_cast<int>(roundf(2.25f * random() + 2.0f));
}

BlockType Chunk::getBlock(Vector2 coords) const 
{
    return blocks[coords.y * CHUNK_WIDTH + coords.x];
}

void Chunk::setBlock(Vector2 coords, BlockType type)
{
    blocks[coords.y * CHUNK_WIDTH + coords.x] = type;
}

void Chunk::draw(TextureManager& textureManager, int chunkX)
{
    for (int i = 0; i < CHUNK_HEIGHT; i++)
    {
        for (int j = 0; j < CHUNK_WIDTH; j++)
        {
            Vector2 localPos = (Vector2){(float)j, (float)i};
            Vector2 pos = (Vector2){(float)(chunkX * CHUNK_WIDTH + j), (float)i};
            BlockType type = getBlock(localPos);
            if (type == BlockType::Air) continue;

            Block block(type);
            block.draw(textureManager, pos);
        }
    }
}
