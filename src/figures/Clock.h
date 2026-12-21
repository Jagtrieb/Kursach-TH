#pragma once
#include "Figure.h"
#include "raylib.h"

//############### DIAL ###############
class Dial:public MyCircle{
    protected:
        MyCircle BackGround;
    public:
        Dial(Vector2 InitPosition, int InitRadius, Style InitStyle = {});
        ~Dial();
        void MoveTo(Vector2 NewPosition) override;
        void Resize(int NewRadius) override;
        void Draw() override;
};

//############### CLOCK HAND ###############
class ClockHand:public Figure{
    protected:
        int width;
        int height;
        float angle;
    public:
        ClockHand(Vector2 InitPosition, int initW, int initH, float initAngle = 0, Style InitStyle = {});
        ~ClockHand();
        void ReAngle(float newAngle);
        void Draw() override;

};

//############### CLOCK ###############
class Clock:public Dial{
    private:
        ClockHand minuteHand;
        ClockHand hourHand;
        int minutes;

    public:
        Clock(Vector2 InitPosition, int InitRadius, int InitMinutes, Style InitStyle = {});
        void Draw() override;
        void MoveTo(Vector2 NewPosition) override;
        void UpdateHands();
};
