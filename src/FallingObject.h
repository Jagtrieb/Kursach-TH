#pragma once
#include "Figure.h"
#include "IDamageable.h"

class Clock;

//############### FALLING OBJECT ###############
class FallingObject:public Point{
    protected:
        int radius;
        float fall_speed;
        float fall_y;
        int spawn_y;

        virtual void OnCollision(IDamageable& target) = 0;

    public:
        FallingObject(int InitX, int InitY, int InitRadius, float InitSpeed);
        void Update(float dt, Clock& clock, int screenWidth, int screenHeight);
        void Respawn(int screenWidth);
};

//############### HAMMER ###############
class Hammer:public FallingObject{
    private:
        void OnCollision(IDamageable& target) override;

    public:
        using FallingObject::FallingObject;
        void Draw() override;
};

//############### GEAR ###############
class Gear:public FallingObject{
    private:
        void OnCollision(IDamageable& target) override;

    public:
        using FallingObject::FallingObject;
        void Draw() override;
};
