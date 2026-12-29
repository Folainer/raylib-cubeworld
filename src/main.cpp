#include <string>
#include <cmath>
#include "raylib.h"
#include "world/textureManager.hpp"
#include "world/block.hpp"
#include "world/player.hpp"
#include "world/world.hpp"
#include "world/blockBreaking.hpp"
#include "core/global.hpp"

int main(void)
{
    const int screenWidth = 1800;
    const int screenHeight = 900;

    
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    HideCursor();

    textureManager.load();

    Camera2D camera = {0};
    camera.target = {player.coords.x + player.size.x / 2.0f, player.coords.y + player.size.y / 2.0f};
    camera.offset = {GetRenderWidth() / 2.0f, GetRenderHeight() / 2.0f};
    camera.rotation = 0;
    camera.zoom = 1;



    SetTargetFPS(60);

    BlockBreaking breakingManager;

    while (!WindowShouldClose())
    {
        Vector2 cursorPosition = GetScreenToWorld2D(GetMousePosition(), camera);

        if (IsKeyPressed(KEY_F11))
        {
            ToggleFullscreen();
        }

        if (IsKeyDown(KEY_RIGHT)) player.coords.x += 2;
        else if (IsKeyDown(KEY_LEFT)) player.coords.x -= 2;
        
        if (IsKeyDown(KEY_DOWN)) player.coords.y += 2;
        else if (IsKeyDown(KEY_UP)) player.coords.y -= 2;

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            breakingManager.start(cursorPosition);
            breakingManager.update(GetFrameTime());

            if (breakingManager.isFinished())
            {
                world.destroy(cursorPosition);
            }
        }
        else
        {
            breakingManager.cancel();
        }

        camera.target = {player.coords.x + player.size.x / 2.0f, player.coords.y + player.size.y / 2.0f};


        BeginDrawing();
            ClearBackground(RAYWHITE);

            BeginMode2D(camera);

            world.draw(camera);

            DrawRectangleLinesEx(
                (Rectangle){player.coords.x, player.coords.y, player.size.x, player.size.y},
                3.0f,
                RED
            );

            DrawRectangle(cursorPosition.x - 1, cursorPosition.y - 9, 3, 19, DARKGRAY);
            DrawRectangle(cursorPosition.x - 9, cursorPosition.y - 1, 19, 3, DARKGRAY);
            
            world.select(cursorPosition);

            // DrawRectangle(-100, -100, 200, 200, RED);
            // DrawRectangle(100, 300, 100, 100, GREEN);
            // DrawTexture(grassTexture, 50, 50, WHITE);
            
            
            EndMode2D();

            std::string text = "X: " + std::to_string((int)round(player.coords.x / Block::TILE_SIZE)) + "\tY: " + std::to_string((int)round(player.coords.y / Block::TILE_SIZE)) + "\tP: " + std::to_string(breakingManager.getProgress());
            DrawText(text.c_str(), 20, 20, 20, BLUE);

        EndDrawing();
    }

    textureManager.unload();
    CloseWindow();
    return 0;
}
