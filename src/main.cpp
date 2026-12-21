#include "Game.h"
#include "raylib.h"

int main() {
    constexpr int screenWidth = 960;
    constexpr int screenHeight = 600;
    constexpr float fieldWidth = 500.0f;
    InitWindow(screenWidth, screenHeight, "Clock");
    SetTargetFPS(60);
    {
        Rectangle field = {(screenWidth - fieldWidth) / 2, 0, fieldWidth, screenHeight};
        Game game_cycle(field, {screenWidth / 2.0f, screenHeight - 70.0f});

        while (!WindowShouldClose()) {
            const float dt = GetFrameTime();
            game_cycle.Update(dt);

            BeginDrawing();
            ClearBackground(BLACK);
            game_cycle.Draw();
            EndDrawing();
        }
    }
    CloseWindow();
}
