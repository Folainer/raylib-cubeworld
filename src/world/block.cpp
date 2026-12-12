#include "block.hpp"

Block::Block(BlockType type)
    : type(type)
{}

void Block::draw(TextureManager& manager, Vector2 position)
{
    if (type == BlockType::Air)
    {
        return;
    }

    const int TILE_SIZE = 80;

    Texture2D& texture = manager.getTexture(type);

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
