#include "paddle.h"

Paddle::Paddle(float x, float y, float width, float height, float sp, Color col) {
    rect = { x, y, width, height };
    speed = sp;
    color = col;
}

void Paddle::Update(int screenWidth) {
    // 左右移动
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        rect.x -= speed;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        rect.x += speed;
    }
    
    // 限制在屏幕内
    if (rect.x < 0) rect.x = 0;
    if (rect.x + rect.width > screenWidth) rect.x = screenWidth - rect.width;
}

void Paddle::Draw() const {
    DrawRectangleRec(rect, color);
}