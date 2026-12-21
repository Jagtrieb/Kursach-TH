#include "projectile.h"
#include "raylib.h"
#include <cmath>

//##################### PROJECTILE ##########################
Projectile::Projectile(Vector2 InitPosition, float InitDirection, Style InitStyle):
    base_speed(300.0f), position(InitPosition), previous_position(InitPosition),
    size(5), style(InitStyle), direction(InitDirection) {}
Projectile::~Projectile(){}

void Projectile::SetSpeed(float NewSpeed){base_speed = NewSpeed;}
float Projectile::GetSpeed(){return base_speed;}

void Projectile::SetPosition(Vector2 NewPosition){
    position = NewPosition;
    previous_position = NewPosition;
}
Vector2 Projectile::GetPosition(){return position;}

void Projectile::SetSize(int NewSize){size = NewSize;}
int Projectile::GetSize(){return size;}

void Projectile::SetStyle(Style NewStyle){style = NewStyle;}
Style Projectile::GetStyle() const{return style;}

void Projectile::SetHitValue(int Value){hit_value = Value;}

bool Projectile::Hits(Vector2 Center, float Radius) const{
    // Проверяем весь путь пули за кадр.
    return CheckCollisionCircleLine(Center, Radius + size, previous_position, position);
}

void Projectile::onHit(IHittable& obj){
    obj.BeingHit(hit_value);
}

void Projectile::Move(float dt){
    previous_position = position;
    float rad_direction = direction * DEG2RAD;
    float distance = GetSpeed() * dt;
    float dx = distance * cos(rad_direction);
    float dy = -distance * sin(rad_direction);
    position.x += dx;
    position.y += dy;
}

//##################### ROUND BULLET ##########################
RoundBullet::RoundBullet(Vector2 InitPosition, float InitDirection, Style InitStyle):
    Projectile(InitPosition, InitDirection, InitStyle), body(InitPosition, size, style){}

void RoundBullet::Update(float dt){
    Move(dt);
}

void RoundBullet::Draw(){
    body.MoveTo(position);
    body.Resize(size);
    body.SetStyle(style);
    body.Draw();
}
