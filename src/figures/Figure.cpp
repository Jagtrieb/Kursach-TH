#include "Figure.h"
#include "raylib.h"

//############### LOCATION ###############
Location::Location(Vector2 InitPosition){
    position = InitPosition;
}

Location::~Location(){}

float Location::GetX() const{
    return position.x;
}

float Location::GetY() const{
    return position.y;
}

void Location::setX(float NewX){
    position.x = NewX;
}

void Location::setY(float NewY){
    position.y = NewY;
}


//############### POINT ###############
Point::Point(Vector2 InitPosition, bool InitVisible) : Location(InitPosition),
visible(InitVisible)
{}

Point::~Point(){}

bool Point::IsVisible() const{
    return visible;
}

void Point::Show(){
    visible = true;
}

void Point::Hide(){
    visible = false;
}

void Point::MoveTo(Vector2 NewPosition){
    setX(NewPosition.x);
    setY(NewPosition.y);
}

//############### FIGURE ###############
Figure::Figure(Vector2 InitPosition, Style InitStyle) : 
    Point(InitPosition), style(InitStyle){}

Figure::~Figure(){}

void Figure::SetStyle(Style NewStyle){
    style = NewStyle;
    SetBrushWidth(NewStyle.brush_thickness);
}

void Figure::ChangeColor(Color NewColor){
    style.color = NewColor;
}

void Figure::EnableFill(){
    style.fill = true;
}

void Figure::DisableFill(){
    style.fill = false;
}

int Figure::GetBrushWidth() const{
    return style.brush_thickness;
}

void Figure::SetBrushWidth(int NewWidth){
    if (NewWidth < 0) NewWidth *= -1;
    style.brush_thickness = NewWidth;
}

//############### CIRCLE ###############
MyCircle::MyCircle(Vector2 InitPosition, int InitRadius, Style InitStyle) : 
    Figure(InitPosition, InitStyle)
{
    if (InitRadius < 0) InitRadius *= -1; 
    radius = InitRadius;
}

int MyCircle::getRadius() const {return radius;}

void MyCircle::Resize(int NewRadius){
    if (NewRadius < 0) NewRadius *= -1; 
    radius = NewRadius;
}

void MyCircle::Draw(){
    if (visible){
        if (style.fill) DrawCircleV(position, radius, style.color);
        else DrawCircleLinesEx(position, radius, style.brush_thickness, style.color);
    }
}

MyCircle::~MyCircle(){}

//############### RECTANGLE ###############
MyRectangle::MyRectangle(Vector2 InitPosition, int InitW, int InitH, Style InitStyle) : 
    Figure(InitPosition, InitStyle)
{
    height = InitH;
    width = InitW;
}

MyRectangle::~MyRectangle(){}

void MyRectangle::Resize(int NewW, int NewH){
    height = NewH;
    width = NewW;
}

void MyRectangle::Draw(){
    if (visible){
        if (style.fill) DrawRectangleV(position, {(float) width, (float) height}, style.color);
        else DrawRectangleLinesEx({position.x, position.y, (float)width, 
            (float)height}, style.brush_thickness, style.color);
    }
}
