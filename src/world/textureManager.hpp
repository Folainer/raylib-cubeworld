#ifndef TEXTURE__MANAGER_HPP
#define TEXTURE__MANAGER_HPP

#include "raylib.h"
#include "block_type.hpp"

class TextureManager
{
    Texture2D grass;
    Texture2D dirt;
    Texture2D oak;
    Texture2D leaves;
    Texture2D sand;
    Texture2D stone;
    Texture2D silverOre;
    Texture2D ironOre;
    Texture2D goldOre;
    Texture2D coalOre;
    Texture2D water;
    Texture2D waterSurface;

    public:
    void load();
    void unload();
    Texture2D& getTexture(BlockType type);
};

#endif