#include "Clock.h"
#include "FallingObject.h"
#include "raylib.h"

int main() {
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Clock");
    SetTargetFPS(60);

    Clock clock(screenWidth / 2, screenHeight - 70, 42, 5 * 60 + 55);
    Hammer hammer(400, -40, 24, 220.0f);
    Gear gear(540, -200, 20, 160.0f);
    FallingObject* objects[] = {&hammer, &gear};

    while (!WindowShouldClose()) {
        if (clock.getHealth() > 0) {
            const float dt = GetFrameTime();
            const int direction = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT);
            clock.Move(direction, dt, screenWidth);
            for (auto* object : objects) object->Update(dt, clock, screenWidth, screenHeight);
            clock.Update(dt);
        }

        BeginDrawing();
        ClearBackground(DARKGRAY);
        clock.Draw();
        for (auto* object : objects) object->Draw();
        DrawText(TextFormat("HP: %d / %d", clock.getHealth(), Clock::max_health), 16, 16, 24, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
}
