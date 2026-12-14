#include <string>
#include <cmath>
#include "raylib.h"
#include "world/textureManager.hpp"
#include "world/block_type.hpp"
#include "world/block.hpp"
#include "world/player.hpp"
#include "world/world.hpp"

int main(void)
{
    const int screenWidth = 1200;
    const int screenHeight = 675;

    
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    TextureManager textureManager;
    textureManager.load();

    Player player;

    Camera2D camera = {0};
    camera.target = {player.coords.x + player.size.x / 2.0f, player.coords.y + player.size.y / 2.0f};
    camera.offset = {GetRenderWidth() / 2.0f, GetRenderHeight() / 2.0f};
    camera.rotation = 0;
    camera.zoom = 1;

    Block b1(BlockType::Grass);
    Block b2(BlockType::Dirt);

    World world(textureManager);


    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        if (IsKeyDown(KEY_RIGHT)) player.coords.x += 2;
        else if (IsKeyDown(KEY_LEFT)) player.coords.x -= 2;
        
        if (IsKeyDown(KEY_DOWN)) player.coords.y += 2;
        else if (IsKeyDown(KEY_UP)) player.coords.y -= 2;

        camera.target = {player.coords.x + player.size.x / 2.0f, player.coords.y + player.size.y / 2.0f};

        BeginDrawing();
            ClearBackground(RAYWHITE);

            BeginMode2D(camera);

            // for (int i = -150; i < 150; i++)
            // {
            //     b1.draw(textureManager, (Vector2){(float)i, 0.0f});

            //     for (int j = 1; j < 50; j++)
            //     {
            //         b2.draw(textureManager, (Vector2){(float)i, (float)j});
            //     }
            // }

            world.draw(camera);

            DrawRectangleLinesEx(
                (Rectangle){player.coords.x, player.coords.y, player.size.x, player.size.y},
                3.0f,
                RED
            );

            // DrawRectangle(-100, -100, 200, 200, RED);
            // DrawRectangle(100, 300, 100, 100, GREEN);
            // DrawTexture(grassTexture, 50, 50, WHITE);
            
            
            EndMode2D();
            // DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);

            std::string text = "X: " + std::to_string((int)round(player.coords.x / Block::TILE_SIZE)) + "\tY: " + std::to_string((int)round(player.coords.y / Block::TILE_SIZE));
            DrawText(text.c_str(), 20, 20, 20, BLUE);

        EndDrawing();
    }

    textureManager.unload();
    CloseWindow();
    return 0;
}
