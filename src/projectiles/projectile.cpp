#include "projectile.h"
#include "raylib.h"
#include <cmath>

//##################### PROJECTILE ##########################
Projectile::Projectile(Vector2 InitPosition, float InitDirection, Style InitStyle):
    base_speed(300.0f), position(InitPosition), damage(1.0f), size(5), direction(InitDirection), style(InitStyle) {}
Projectile::~Projectile(){}

void Projectile::SetSpeed(float NewSpeed){base_speed = NewSpeed;}
float Projectile::GetSpeed(){return base_speed;}

void Projectile::SetPosition(Vector2 NewPosition){position = NewPosition;}
Vector2 Projectile::GetPosition(){return position;}

void Projectile::SetSize(int NewSize){size = NewSize;}
int Projectile::GetSize(){return size;}

void Projectile::SetStyle(Style NewStyle){style = NewStyle;}
Style Projectile::GetStyle() const{return style;}

void Projectile::onHit(IHittable& obj){
    obj.BeingHit();
}

void Projectile::Move(float dt){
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