#ifndef BRICK_H
#define BRICK_H

#include "raylib.h"
#include "GameObject.h"

// 得分计算器类（函数重载）
class ScoreCalculator {
public:
    static int CalculateScore(int brickType) {
        switch (brickType) {
            case 1: return 10;   // 普通砖块
            case 2: return 20;   // 金色砖块
            case 3: return -5;   // 炸弹砖块
            default: return 0;
        }
    }
    
    static int CalculateScore(int brickType, int combo) {
        return CalculateScore(brickType) + combo * 2;
    }
};

class Brick : public GameObject {
private:
    Rectangle rect;
    bool active;
    Color color;
    int type;           // 1=普通, 2=金色, 3=炸弹
    int scoreValue;

public:
    Brick(float x, float y, float width, float height, Color col, int t = 1);
    
    void Update() override { }  // 砖块不需要每帧更新
    void Draw() const override;
    bool CheckCollision(Vector2 ballPos, float ballRadius);
    
    bool IsActive() const { return active; }
    Rectangle GetRect() const { return rect; }
    int GetType() const { return type; }
    int GetScoreValue() const { return scoreValue; }
    void Deactivate() { active = false; }
};

#endif
