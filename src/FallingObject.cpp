#include "FallingObject.h"
#include "Clock.h"
#include <cmath>

//############### FALLING OBJECT ###############
FallingObject::FallingObject(int InitX, int InitY, int InitRadius, float InitSpeed):
    Point(InitX, InitY), radius(InitRadius), fall_speed(InitSpeed), fall_y(InitY), spawn_y(InitY){}

void FallingObject::Update(float dt, Clock& clock, int screenWidth, int screenHeight){
    if (clock.getHealth() == 0 || dt <= 0.0f) return;

    const float speed_multiplier = 1.0f - 0.25f * (Clock::max_health - clock.getHealth());
    const Vector2 start{static_cast<float>(x), fall_y};
    fall_y += fall_speed * speed_multiplier * dt;
    MoveTo(x, static_cast<int>(lround(fall_y)));

    // Check the whole vertical path, not just the end position of this frame.
    const Vector2 end{static_cast<float>(x), fall_y};
    const Vector2 center{static_cast<float>(clock.GetX()), static_cast<float>(clock.GetY())};
    if (CheckCollisionCircleLine(center, clock.getRadius() + radius, start, end)) {
        OnCollision(clock);
        if (clock.getHealth() == 0) Hide();
        else Respawn(screenWidth);
    } else if (fall_y - radius > screenHeight) {
        Respawn(screenWidth);
    }
}

void FallingObject::Respawn(int screenWidth){
    const int NewX = GetRandomValue(radius, screenWidth - radius);
    fall_y = spawn_y;
    MoveTo(NewX, spawn_y);
}

//############### HAMMER ###############
void Hammer::OnCollision(IDamageable& target){
    target.TakeDamage(1);
}

void Hammer::Draw(){
    if (!visible) return;
    DrawRectangle(x - radius / 5, y - radius / 4, radius * 2 / 5, radius, BROWN);
    DrawRectangle(x - radius * 3 / 4, y - radius * 2 / 3,
                  radius * 3 / 2, radius * 2 / 3, LIGHTGRAY);
}

//############### GEAR ###############
void Gear::OnCollision(IDamageable& target){
    target.Heal(1);
}

void Gear::Draw(){
    if (!visible) return;
    DrawCircle(x, y, radius * 0.75f, GOLD);
    for (int i = 0; i < 8; ++i) {
        DrawRectanglePro({static_cast<float>(x), static_cast<float>(y), radius * 0.35f, radius * 0.4f},
                         {radius * 0.175f, static_cast<float>(radius)}, i * 45.0f, GOLD);
    }
    DrawCircle(x, y, radius * 0.30f, DARKGRAY);
}
