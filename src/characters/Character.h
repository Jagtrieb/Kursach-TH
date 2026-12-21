#pragma once

#include "IHittable.h"
#include "raylib.h"
#include "../IHittable.h"


//##################### CHARACTER ##########################
class Character{
    protected:
        Vector2 position;
        float base_speed = 200.0f;
        float hitbox_radius = 5.0f;
        Texture2D sprite;
    public:
        Character(Vector2 InitPosition);
        virtual ~Character();
        void Move(float direction, float dt);
        void SetPosition(Vector2 NewPosition);
        Vector2 GetPosition() const;
        void SetSpeed(float NewSpeed);
        virtual float GetSpeed() const;
        void SetHitboxR(float NewRadius);
        float GetHitboxR() const;
        void SetSprite(Texture2D NewSprite);
        virtual void Draw();
        virtual void Update(float dt) = 0;
};

//##################### PLAYER ##########################
class Player: public Character{
    protected:
        int power = 0;
        float focus_speed = 100.0f;
        bool is_focused = false;
        float invuln_time = 1.0f;
        float shot_interval = 0.1f;
        float reload_counter = 0.0f;
    public:
        Player(Vector2 InitPosition);
        ~Player();
        void SetPower(int NewPower);
        int GetPower() const;
        void ChangePower(int dp);
        void SetFocusSpeed(float NewFSpeed);
        float GetFocusSpeed() const;
        float GetSpeed() const override;
        bool TryShoot();
        void Focus();
        void UnFocus();
        void Update(float dt) override;
};

//##################### ENEMY ##########################
class Enemy: public Character, public IHittable{
    protected:
        int max_hp = 1;
        int hp = 1;
    public:   
        Enemy(Vector2 InitPosition, int InitMaxHP = 1);
        ~Enemy();
        void SetHP(int NewHP);
        int GetHP() const;
        void SetMaxHP(int NewMaxHP);
        int GetMaxHP() const;
        void BeingHit() override;
        bool IsAlive() const;
};