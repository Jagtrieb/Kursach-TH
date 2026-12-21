#pragma once
#include "raylib.h"

//############### FIGURE STYLE ###############
struct Style{
    Color color = {255, 0, 0, 255};
    int brush_thickness = 1;
    bool fill = false;
};

//############### LOCATION ###############
class Location{
    protected:
        Vector2 position;
    public:
        Location(Vector2 InitPosition);
        virtual ~Location();
        float GetX() const;
        float GetY() const;
        void setX(float NewX);
        void setY(float NewY);
};

//############### POINT ###############
class Point:public Location{
    protected:
        bool visible;
    public:
        Point (Vector2 InitPosition, bool InitVisible = true);
        ~Point();
        bool IsVisible() const;
        void Show();
        void Hide();
        virtual void Draw() = 0;
        virtual void MoveTo(Vector2 NewPosition);
};

//############### FIGURE ###############
class Figure:public Point{
    protected:
        Style style;
    
    public:
    Figure(Vector2 InitPosition, Style InitStyle = {});
    ~Figure();
    void SetStyle(Style NewStyle);
    void EnableFill();
    void DisableFill();
    int GetBrushWidth() const;
    void SetBrushWidth(int NewWidth);
    void ChangeColor(Color NewColor);
};

//############### CIRCLE ###############
class MyCircle:public Figure{
    protected:
        int radius;
    public:
        MyCircle(Vector2 InitPosition, int InitRadius, Style InitStyle = {});
        ~MyCircle();
        virtual void Resize(int NewRadius);
        void Draw() override;
        int getRadius() const;
};

//############### RECTANGLE ###############
class MyRectangle:public Figure{
    protected:
        int width;
        int height;
    public:
        MyRectangle(Vector2 InitPosition, int initW, int initH, Style InitStyle = {});
        ~MyRectangle();
        void Resize(int NewW, int NewH);
        void Draw() override;
};
