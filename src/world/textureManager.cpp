#include "textureManager.hpp"

void TextureManager::load()
{
    grass = LoadTexture("./texture/grass.png");
    dirt = LoadTexture("./texture/dirt.png");
    oak = LoadTexture("./texture/oak.png");
    leaves = LoadTexture("./texture/leaves.png");
    sand = LoadTexture("./texture/sand.png");
    stone = LoadTexture("./texture/stone.png");
    silverOre = LoadTexture("./texture/silver-ore.png");
    ironOre = LoadTexture("./texture/iron-ore.png");
    goldOre = LoadTexture("./texture/gold-ore.png");
    coalOre = LoadTexture("./texture/coal-ore.png");
    water = LoadTexture("./texture/water.png");
    waterSurface = LoadTexture("./texture/water_surface.png");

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
    UnloadTexture(stone);
    UnloadTexture(silverOre);
    UnloadTexture(ironOre);
    UnloadTexture(goldOre);
    UnloadTexture(coalOre);
    UnloadTexture(water);
    UnloadTexture(waterSurface);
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
        return sand;
    case BlockType::Stone:
        return stone;
    case BlockType::SilverOre:
        return silverOre;
    case BlockType::IronOre:
        return ironOre;
    case BlockType::GoldOre:
        return goldOre;
    case BlockType::CoalOre:
        return coalOre;
    case BlockType::Water:
        return water;
        case BlockType::WaterSurface:
        default:
        return waterSurface;
    }
}
