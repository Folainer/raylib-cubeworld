#include "block.hpp"
#include "../core/global.hpp"
#include "math.h"

Block::Block(BlockType type)
    : type(type)
{}

void Block::draw(Vector2 position)
{
    if (type == BlockType::Air)
    {
        return;
    }

    Texture2D& texture = textureManager.getTexture(type);

    Rectangle source = {
        0,
        0,
        (float)texture.width,
        (float)texture.height
    };

    Rectangle dest = {
        (float)TILE_SIZE * position.x,
        (float)TILE_SIZE * position.y,
        (float)TILE_SIZE,
        (float)TILE_SIZE
    };

    Vector2 origin = {0, 0};

    DrawTexturePro(texture, source, dest, origin, 0.0f, WHITE);
}

void Block::selectBlock(Vector2 position)
{
    Vector2 newPosition = (Vector2){(floorf(position.x / TILE_SIZE)) * TILE_SIZE, (floorf(position.y / TILE_SIZE)) * TILE_SIZE};

    Texture2D& texture = textureManager.getTexture(BlockType::Dirt);

    Rectangle source = {
        0,
        0,
        (float)texture.width,
        (float)texture.height
    };

    Rectangle dest = {
        (float)TILE_SIZE * newPosition.x,
        (float)TILE_SIZE * newPosition.y,
        (float)TILE_SIZE,
        (float)TILE_SIZE
    };

    DrawRectangleLinesEx(
                (Rectangle){newPosition.x, newPosition.y, (float)TILE_SIZE, (float)TILE_SIZE},
                2.0f,
                LIGHTGRAY
    );
}
