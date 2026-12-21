#include "Character.h"
#include "raylib.h"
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
Player::Player(Vector2 InitPosition):Character(InitPosition){}
Player::~Player(){}

void Player::SetPower(int NewPower){power = NewPower;}
int Player::GetPower() const{return power;}
void Player::ChangePower(int dp){power += dp;}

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

void Player::Focus(){is_focused = true;}
void Player::UnFocus(){is_focused = false;}

void Player::Update(float dt){
    reload_counter -= dt;
    if (reload_counter <= 0.0f) reload_counter = 0.0f;
}

//##################### ENEMY ##########################
Enemy::Enemy(Vector2 InitPosition, int InitMaxHP):
    Character(InitPosition), max_hp(InitMaxHP), hp(InitMaxHP) {}
Enemy::~Enemy(){}

void Enemy::SetHP(int NewHP){hp = NewHP;}
int Enemy::GetHP() const{return hp;}

void Enemy::SetMaxHP(int NewMaxHP){max_hp = NewMaxHP;}
int Enemy::GetMaxHP() const{return max_hp;}

void Enemy::BeingHit(){
    // hp -= amount;
    // if (hp <= 0){
    //     hp = 0;
    // }
}

bool Enemy::IsAlive() const{return hp > 0;}
