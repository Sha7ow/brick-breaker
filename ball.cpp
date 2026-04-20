#include "ball.h"

Ball::Ball(Vector2 pos, Vector2 vel, float r, Color col) {
    position = pos;
    velocity = vel;
    radius = r;
    color = col;
}

void Ball::Update() {
    position.x += velocity.x;
    position.y += velocity.y;
}

void Ball::Draw() const {
    DrawCircleV(position, radius, color);
}

void Ball::CheckBoundaryCollision(int screenWidth, int screenHeight) {
    if (position.x - radius <= 0 || position.x + radius >= screenWidth) {
        velocity.x *= -1;
    }
    if (position.y - radius <= 0) {
        velocity.y *= -1;
    }
}
