#include "Character.h"
#include "raylib.h"

//##################### CHARACTER ##########################
Character::Character(Vector2 InitPosition): position(InitPosition){}
Character::~Character(){}

void Character::Move(Vector2 ds){
    position.x += ds.x;
    position.y += ds.y;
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

void Player::Focus(){is_focused = true;}
void Player::UnFocus(){is_focused = false;}

void Player::Draw(){}

//##################### ENEMY ##########################
Enemy::Enemy(Vector2 InitPosition, int InitMaxHP):
    Character(InitPosition), max_hp(InitMaxHP), hp(InitMaxHP) {}
Enemy::~Enemy(){}

void Enemy::SetHP(int NewHP){hp = NewHP;}
int Enemy::GetHP() const{return hp;}

void Enemy::SetMaxHP(int NewMaxHP){max_hp = NewMaxHP;}
int Enemy::GetMaxHP() const{return max_hp;}

void Enemy::TakeDamage(int amount){
    hp -= amount;
    if (hp <= 0){
        hp = 0;
    }
}

bool Enemy::IsAlive() const{return hp > 0;}
