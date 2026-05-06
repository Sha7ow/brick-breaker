#ifndef PADDLE_H
#define PADDLE_H

#include "raylib.h"

class Paddle {
private:
    Rectangle rect;
    float speed;
    Color color;

public:
    Paddle() : rect{0, 0, 100, 20}, speed(8), color(BLUE) {}
    Paddle(float x, float y, float width, float height, float sp, Color col);
    void Update(int screenWidth);
    void Draw() const;
    Rectangle GetRect() const { return rect; }
    float GetSpeed() const { return speed; }
    void SetRect(Rectangle r) { rect = r; }
};

#endif
