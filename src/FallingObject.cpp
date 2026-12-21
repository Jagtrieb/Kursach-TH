#include "FallingObject.h"
#include "characters/Character.h"

//############### FALLING OBJECT ###############
FallingObject::FallingObject(Vector2 InitPosition, Color InitColor):
    position(InitPosition), color(InitColor){}

Rectangle FallingObject::GetBounds() const{
    return {position.x - size / 2, position.y - size / 2, size, size};
}

void FallingObject::Update(float dt){
    position.y += fall_speed * dt;
}

void FallingObject::Draw() const{
    Rectangle bounds = GetBounds();
    DrawRectangleRec(bounds, color);
    DrawRectangleLinesEx(bounds, 2, WHITE);
}

//############### SCORE PICKUP ###############
ScorePickup::ScorePickup(Vector2 InitPosition):FallingObject(InitPosition, BLUE){}

void ScorePickup::OnCollision(Player& player){
    player.AddScore(value);
}

//############### POWER PICKUP ###############
PowerPickup::PowerPickup(Vector2 InitPosition):FallingObject(InitPosition, RED){}

void PowerPickup::OnCollision(Player& player){
    player.ChangePower(1);
}
