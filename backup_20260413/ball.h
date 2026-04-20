cat > ball.h << 'EOF'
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
    Ball(Vector2 pos, Vector2 vel, float r, Color col);
    void Update();
    void Draw() const;
    void CheckBoundaryCollision(int screenWidth, int screenHeight);
    Vector2 GetPosition() const { return position; }
    void SetPosition(Vector2 pos) { position = pos; }  // 添加这个方法
    float GetRadius() const { return radius; }
    void SetVelocity(Vector2 vel) { velocity = vel; }
    Vector2 GetVelocity() const { return velocity; }
};

#endif
EOF