#include "brick.h"
#include <cmath>

Brick::Brick(float x, float y, float width, float height, Color col, int t) {
    rect = { x, y, width, height };
    active = true;
    color = col;
    type = t;
    
    // 根据类型设置得分
    if (type == 1) {
        scoreValue = 100;  // 特殊砖块基础分
    } else {
        scoreValue = 10;   // 普通砖块得分
    }
}

void Brick::Draw() const {
    if (active) {
        DrawRectangleRec(rect, color);
        
        // 特殊砖块加金色边框效果
        if (type == 1) {
            DrawRectangleLines(rect.x, rect.y, rect.width, rect.height, GOLD);
        } else {
            DrawRectangleLines(rect.x, rect.y, rect.width, rect.height, BLACK);
        }
    }
}

bool Brick::CheckCollision(Vector2 ballPos, float ballRadius) {
    if (!active) return false;
    
    // 计算球心到矩形最近点的距离
    float closestX = fmax(rect.x, fmin(ballPos.x, rect.x + rect.width));
    float closestY = fmax(rect.y, fmin(ballPos.y, rect.y + rect.height));
    
    float dx = ballPos.x - closestX;
    float dy = ballPos.y - closestY;
    float distance = sqrt(dx*dx + dy*dy);
    
    if (distance < ballRadius) {
        active = false;
        return true;
    }
    return false;
}