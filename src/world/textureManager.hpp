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

    public:
    void load();
    void unload();
    Texture2D& getTexture(BlockType type);
};

#endif