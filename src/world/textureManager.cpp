#include "textureManager.hpp"

void TextureManager::load()
{
    grass = LoadTexture("./texture/grass.png");
    dirt = LoadTexture("./texture/dirt.png");
    oak = LoadTexture("./texture/oak.png");
    leaves = LoadTexture("./texture/leaves.png");
    sand = LoadTexture("./texture/sand.png");

    TraceLog(LOG_INFO, "Working directory: %s", GetWorkingDirectory());

    TraceLog(LOG_INFO, "Grass: %d", IsTextureValid(grass));
    TraceLog(LOG_INFO, "Dirt: %d", IsTextureValid(dirt));
    TraceLog(LOG_INFO, "Oak: %d", IsTextureValid(oak));
    TraceLog(LOG_INFO, "Leaves: %d", IsTextureValid(leaves));
    TraceLog(LOG_INFO, "Sand: %d", IsTextureValid(sand));
}

void TextureManager::unload()
{
    UnloadTexture(grass);
    UnloadTexture(dirt);
    UnloadTexture(oak);
    UnloadTexture(leaves);
    UnloadTexture(sand);
}

Texture2D& TextureManager::getTexture(BlockType type)
{
    switch (type)
    {
    case BlockType::Grass:
        return grass;
    case BlockType::Dirt:
        return dirt;
    case BlockType::Oak:
        return oak;
    case BlockType::Leaves:
        return leaves;
    case BlockType::Sand:
    default:
        return sand;
    }
}
