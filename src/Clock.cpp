#include "Clock.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>

namespace {
    int Scale(int val, double k) {
        return std::max(1, (int)lround(val * k));
    }
}
using namespace std;

//############### DIAL ###############
Dial::Dial(Vector2 InitPosition, int InitRadius, Style InitStyle):
    MyCircle(InitPosition, InitRadius, InitStyle),
    BackGround(InitPosition, InitRadius, {.color=WHITE, .fill=true})
{}

Dial::~Dial() {}

void Dial::MoveTo(Vector2 NewPosition){
    MyCircle::MoveTo(NewPosition);
    BackGround.MoveTo(NewPosition);
}

void Dial::Resize(int NewRadius){
    MyCircle::Resize(NewRadius);
    BackGround.Resize(NewRadius);
}

void Dial::Draw(){
    if (visible){
        BackGround.Draw();
        MyCircle::Draw();
    }
}



//############### CLOCK HAND ###############
ClockHand::ClockHand(Vector2 InitPosition, int InitW, int InitH, float InitAngle, Style InitStyle) :
    Figure(InitPosition, InitStyle)
{
    height = InitH;
    width = InitW;
    angle = InitAngle;
}

ClockHand::~ClockHand() {}

void ClockHand::ReAngle(float NewAngle){
    angle = NewAngle;
}

void ClockHand::Draw(){
    if (visible){
        DrawRectanglePro({position.x, position.y, (float)width, (float)height},
                 {width / 2.0f, (float)height}, angle, style.color);
    }
}

//############### CLOCK ###############
Clock::Clock(Vector2 InitPosition, int InitRadius, int InitMinutes, Style InitStyle):
    Dial(InitPosition, InitRadius, InitStyle),
    minuteHand(InitPosition, Scale(InitRadius, 0.05), Scale(InitRadius, 0.75), 0, {.color=GREEN, .fill=true}),
    hourHand(InitPosition, Scale(InitRadius, 0.1), Scale(InitRadius, 0.6), 0, {.color=BLACK, .fill=true}),
    minutes(InitMinutes)
{
    SetBrushWidth(4);
    UpdateHands();
}

void Clock::Draw(){
    if (!visible) return;
    Dial::Draw();
    minuteHand.Draw();
    hourHand.Draw();
}

void Clock::MoveTo(Vector2 NewPosition){
    Dial::MoveTo(NewPosition);
    minuteHand.MoveTo(NewPosition);
    hourHand.MoveTo(NewPosition);
}

void Clock::UpdateHands(){
    minuteHand.ReAngle(minutes % 60 * 6);
    hourHand.ReAngle(minutes * 0.5);
}
