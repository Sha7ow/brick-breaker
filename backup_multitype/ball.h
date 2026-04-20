#ifndef BALL_H
#define BALL_H

#include "raylib.h"

class Ball {
private:
    Vector2 position;
    Vector2 velocity;
    float radius;
    Color color;

public:
    // 默认构造函数
    Ball() : position{0, 0}, velocity{0, 0}, radius(8), color(RED) {}
    // 带参数构造函数
    Ball(Vector2 pos, Vector2 vel, float r, Color col);
    void Update();
    void Draw() const;
    void CheckBoundaryCollision(int screenWidth, int screenHeight);
    Vector2 GetPosition() const { return position; }
    void SetPosition(Vector2 pos) { position = pos; }
    float GetRadius() const { return radius; }
    void SetVelocity(Vector2 vel) { velocity = vel; }
    Vector2 GetVelocity() const { return velocity; }
};

#endif
