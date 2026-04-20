#ifndef PADDLE_H
#define PADDLE_H

#include "raylib.h"

class Paddle {
private:
    Rectangle rect;
    float speed;
    Color color;

public:
    // 默认构造函数
    Paddle() : rect{0, 0, 100, 20}, speed(8), color(BLUE) {}
    // 带参数构造函数
    Paddle(float x, float y, float width, float height, float sp, Color col);
    void Update(int screenWidth);
    void Draw() const;
    Rectangle GetRect() const { return rect; }
    float GetSpeed() const { return speed; }
    void SetRect(Rectangle r) { rect = r; }
};

#endif
