#pragma once

#include "IHittable.h"
#include "IShooter.h"
#include "raylib.h"


//##################### CHARACTER ##########################
class Character{
    protected:
        Vector2 position;
        float base_speed = 200.0f;
        float hitbox_radius = 5.0f;
        Texture2D sprite{};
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
struct PlayerStats{
    int lives = 3;
    int score = 0;
};

class Player: public Character, public IShooter, public IHittable{
    protected:
        PlayerStats& stats;
        int power = 0;
        float focus_speed = 100.0f;
        bool is_focused = false;
        float invuln_time = 1.0f;
        float invuln_counter = 0.0f;
        float shot_interval = 0.1f;
        float reload_counter = 0.0f;
    public:
        Player(Vector2 InitPosition, PlayerStats& InitStats);
        ~Player();
        void SetPower(int NewPower);
        int GetPower() const;
        int GetShotCount() const;
        void ChangePower(int dp);
        void SetFocusSpeed(float NewFSpeed);
        float GetFocusSpeed() const;
        float GetSpeed() const override;
        bool TryShoot() override;
        void BeingHit(int Value) override;
        void AddScore(int Value);
        void Reset(Vector2 StartPoint);
        void Focus();
        void UnFocus();
        void Update(float dt) override;
        void Draw() override;
};

//##################### ENEMY ##########################
class Enemy: public Character, public IHittable{
    protected:
        int max_hp = 1;
        int hp = 1;
        bool shot_ready = false;
    public:
        Enemy(Vector2 InitPosition, int InitMaxHP = 1);
        ~Enemy();
        void SetHP(int NewHP);
        int GetHP() const;
        void SetMaxHP(int NewMaxHP);
        int GetMaxHP() const;
        void BeingHit(int Value) override;
        bool IsAlive() const;
        bool HasShot() const;
};

//##################### BASIC ENEMY ##########################
class BasicEnemy: public Enemy{
    private:
        float center_x;
        float direction = 315.0f;
    public:
        BasicEnemy(Vector2 InitPosition);
        void Update(float dt) override;
        void Draw() override;
};

//##################### SHOOTER ENEMY ##########################
class ShooterEnemy: public Enemy, public IShooter{
    private:
        float stop_y;
        float shot_interval = 1.4f;
        float reload_counter = 0.0f;
    public:
        ShooterEnemy(Vector2 InitPosition);
        bool TryShoot() override;
        void Update(float dt) override;
        void Draw() override;
};
