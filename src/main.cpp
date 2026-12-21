#include "Game.h"
#include "raylib.h"

int main() {
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Clock");
    SetTargetFPS(60);
    {
        Game game_cycle({0, 300, 500, 500}, {200, 530});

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
