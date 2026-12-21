#pragma once
#include "raylib.h"

class Player;

//############### FALLING OBJECT ###############
class FallingObject{
    protected:
        Vector2 position;
        float fall_speed = 105.0f;
        float size = 20.0f;
        Color color;
    public:
        FallingObject(Vector2 InitPosition, Color InitColor);
        virtual ~FallingObject() = default;
        Rectangle GetBounds() const;
        void Update(float dt);
        void Draw() const;
        virtual void OnCollision(Player& player) = 0;
};

//############### SCORE PICKUP ###############
class ScorePickup: public FallingObject{
    public:
        static constexpr int value = 100;
        ScorePickup(Vector2 InitPosition);
        void OnCollision(Player& player) override;
};

//############### POWER PICKUP ###############
class PowerPickup: public FallingObject{
    public:
        PowerPickup(Vector2 InitPosition);
        void OnCollision(Player& player) override;
};
