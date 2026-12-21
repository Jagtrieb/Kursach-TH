#include "Character.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>

//##################### CHARACTER ##########################
Character::Character(Vector2 InitPosition): position(InitPosition){}
Character::~Character(){}

void Character::Move(float direction, float dt){
    float rad_direction = direction * DEG2RAD;
    float speed = GetSpeed();
    float dx = speed * cos(rad_direction) * dt;
    float dy = -1 * speed * sin(rad_direction) * dt;
    position.x += dx;
    position.y += dy;
}
void Character::SetPosition(Vector2 NewPosition){
    position = NewPosition;
}
Vector2 Character::GetPosition() const {return position;}

void Character::SetSpeed(float NewSpeed){
    base_speed = NewSpeed;
}
float Character::GetSpeed() const {return base_speed;}

void Character::SetHitboxR(float NewRadius){
    hitbox_radius = NewRadius;
}
float Character::GetHitboxR()const{return hitbox_radius;}

void Character::SetSprite(Texture2D NewSprite){sprite = NewSprite;}

void Character::Draw(){
    Rectangle src = {0.0f, 0.0f, (float)sprite.width, (float)sprite.height};
    Rectangle dest = {position.x, position.y, (float)sprite.width, (float)sprite.height};
    Vector2 origin = {dest.width / 2, dest.height / 2};
    DrawTexturePro(sprite, src, dest, origin, 0.0f, WHITE);
}

//##################### PLAYER ##########################
Player::Player(Vector2 InitPosition, PlayerStats& InitStats):
    Character(InitPosition), stats(InitStats){}
Player::~Player(){}

void Player::SetPower(int NewPower){power = NewPower;}
int Player::GetPower() const{return power;}
int Player::GetShotCount() const{
    if (power >= 15) return 3;
    if (power >= 5) return 2;
    return 1;
}
void Player::ChangePower(int dp){power += dp;}
void Player::AddScore(int Value){stats.score += Value;}

void Player::SetFocusSpeed(float NewFSpeed){focus_speed = NewFSpeed;}
float Player::GetFocusSpeed() const{return focus_speed;}

float Player::GetSpeed() const {
    if (is_focused) return focus_speed;
    return base_speed;
}

bool Player::TryShoot(){
    if (reload_counter > 0.0f) return false;
    reload_counter = shot_interval;
    return true;
}

void Player::BeingHit(int Value){
    if (invuln_counter > 0.0f || stats.lives == 0) return;
    stats.lives--;
    stats.score = std::max(0, stats.score - Value);
    invuln_counter = invuln_time;
}

void Player::Reset(Vector2 StartPoint){
    position = StartPoint;
    stats = {};
    power = 0;
    is_focused = false;
    invuln_counter = 0.0f;
    reload_counter = 0.0f;
}

void Player::Focus(){is_focused = true;}
void Player::UnFocus(){is_focused = false;}

void Player::Update(float dt){
    reload_counter = std::max(0.0f, reload_counter - dt);
    invuln_counter = std::max(0.0f, invuln_counter - dt);
}

void Player::Draw(){
    if (IsTextureValid(sprite)) Character::Draw();
    else DrawPoly(position, 3, 16, -90, SKYBLUE);
    if (invuln_counter > 0.0f) DrawCircleLinesEx(position, 39, 3, GOLD);
    if (is_focused){
        DrawCircleV(position, hitbox_radius + 2, WHITE);
        DrawCircleV(position, hitbox_radius, RED);
    }
}

//##################### ENEMY ##########################
Enemy::Enemy(Vector2 InitPosition, int InitMaxHP):
    Character(InitPosition), max_hp(InitMaxHP), hp(InitMaxHP) {}
Enemy::~Enemy(){}

void Enemy::SetHP(int NewHP){hp = NewHP;}
int Enemy::GetHP() const{return hp;}

void Enemy::SetMaxHP(int NewMaxHP){max_hp = NewMaxHP;}
int Enemy::GetMaxHP() const{return max_hp;}

void Enemy::BeingHit(int Value){
    if (Value > 0) hp = std::max(0, hp - Value);
}

bool Enemy::IsAlive() const{return hp > 0;}
bool Enemy::HasShot() const{return shot_ready;}

//##################### BASIC ENEMY ##########################
BasicEnemy::BasicEnemy(Vector2 InitPosition):
    Enemy(InitPosition, 3), center_x(InitPosition.x){
    base_speed = 120.0f;
    hitbox_radius = 16.0f;
}

void BasicEnemy::Update(float dt){
    Move(direction, dt);
    if (position.x >= center_x + 42.0f) direction = 225.0f;
    if (position.x <= center_x - 42.0f) direction = 315.0f;
}

void BasicEnemy::Draw(){
    if (IsTextureValid(sprite)) return Character::Draw();
    DrawPoly(position, 4, 20, 0, GREEN);
    DrawPoly(position, 4, 14, 0, DARKGREEN);
    DrawPoly(position, 4, 8, 0, WHITE);
}

//##################### SHOOTER ENEMY ##########################
ShooterEnemy::ShooterEnemy(Vector2 InitPosition):
    Enemy(InitPosition, 6), stop_y(InitPosition.y + 110.0f){
    base_speed = 100.0f;
    hitbox_radius = 18.0f;
}

bool ShooterEnemy::TryShoot(){
    if (position.y < stop_y || reload_counter > 0.0f) return false;
    reload_counter = shot_interval;
    return true;
}

void ShooterEnemy::Update(float dt){
    position.y = std::min(stop_y, position.y + base_speed * dt);
    reload_counter = std::max(0.0f, reload_counter - dt);
    shot_ready = TryShoot();
}

void ShooterEnemy::Draw(){
    if (IsTextureValid(sprite)) return Character::Draw();
    DrawRectangleV({position.x - 4, position.y}, {8, 23}, GOLD);
    DrawPoly(position, 8, 20, 22.5f, GOLD);
    DrawCircleV(position, 15, MAROON);
    DrawCircleV(position, 8, ORANGE);
    DrawCircleV(position, 4, WHITE);
}
