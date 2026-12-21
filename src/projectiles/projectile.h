#pragma once
#include "raylib.h"
#include "../figures/Figure.h"
#include "../IHittable.h"

class Projectile{
    protected:
        float base_speed;
        Vector2 position;
        Vector2 previous_position;
        int hit_value = 1;
        int size;
        Style style;
        float direction;
    public:
        Projectile(Vector2 InitPosition, float InitDirection = 0.0f, Style InitStyle = {});
        virtual ~Projectile();
        void SetSpeed(float NewSpeed);
        float GetSpeed();
        void SetPosition(Vector2 NewPosition);
        Vector2 GetPosition();
        void SetSize(int NewSize);
        int GetSize();
        void SetStyle(Style NewStyle);
        Style GetStyle() const;
        void SetHitValue(int Value);
        bool Hits(Vector2 Center, float Radius) const;
        void onHit(IHittable& obj);
        virtual void Move(float dt);
        virtual void Draw() = 0;
        virtual void Update(float dt) = 0;
};

class RoundBullet: public Projectile{
    protected:
        MyCircle body;
    public:
        RoundBullet(Vector2 InitPosition, float InitDirection = 0.0f, Style InitStyle = {});
        void Draw() override;
        void Update(float dt) override;
};
