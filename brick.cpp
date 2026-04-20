#include "brick.h"
#include <cmath>

Brick::Brick(float x, float y, float width, float height, Color col, int t) {
    rect = { x, y, width, height };
    active = true;
    color = col;
    type = t;
    
    // 使用重载的得分计算函数
    if (type == 2) {
        scoreValue = ScoreCalculator::CalculateScore(2);  // 金色砖块20分
    } else if (type == 3) {
        scoreValue = ScoreCalculator::CalculateScore(3);  // 炸弹砖块-5分
    } else {
        scoreValue = ScoreCalculator::CalculateScore(1);  // 普通砖块10分
    }
}

void Brick::Draw() const {
    if (active) {
        DrawRectangleRec(rect, color);
        if (type == 2) {
            DrawRectangleLines(rect.x, rect.y, rect.width, rect.height, GOLD);  // 金色边框
        } else if (type == 3) {
            DrawRectangleLines(rect.x, rect.y, rect.width, rect.height, DARKBROWN);  // 炸弹边框
        } else {
            DrawRectangleLines(rect.x, rect.y, rect.width, rect.height, BLACK);
        }
    }
}

bool Brick::CheckCollision(Vector2 ballPos, float ballRadius) {
    if (!active) return false;
    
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
