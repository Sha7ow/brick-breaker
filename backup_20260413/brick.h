#ifndef BRICK_H
#define BRICK_H

#include "raylib.h"

class Brick {
private:
    Rectangle rect;
    bool active;
    Color color;
    int type;           // 0=普通砖块, 1=特殊砖块
    int scoreValue;     // 得分值

public:
    // 构造函数
    Brick(float x, float y, float width, float height, Color col, int t = 0);
    
    // 绘制
    void Draw() const;
    
    // 碰撞检测
    bool CheckCollision(Vector2 ballPos, float ballRadius);
    
    // 获取状态
    bool IsActive() const { return active; }
    Rectangle GetRect() const { return rect; }
    int GetType() const { return type; }
    int GetScoreValue() const { return scoreValue; }
    
    // 设置砖块为消失
    void Deactivate() { active = false; }
};

#endif