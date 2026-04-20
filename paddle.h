#ifndef PADDLE_H
#define PADDLE_H

#include "raylib.h"
#include "GameObject.h"

class Paddle : public GameObject {
private:
    Rectangle rect;
    float speed;
    Color color;

public:
    Paddle(float x, float y, float width, float height, float sp, Color col);
    
    void Update(int screenWidth);
    void Update() override { }  // 多态需要，但实际用带参数的版本
    void Draw() const override;
    
    Rectangle GetRect() const { return rect; }
    float GetSpeed() const { return speed; }
    void SetRect(Rectangle r) { rect = r; }
};

#endif
