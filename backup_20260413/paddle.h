cat > paddle.h << 'EOF'
#ifndef PADDLE_H
#define PADDLE_H

#include "raylib.h"

class Paddle {
private:
    Rectangle rect;
    float speed;
    Color color;

public:
    Paddle(float x, float y, float width, float height, float sp, Color col);
    void Update(int screenWidth);
    void Draw() const;
    Rectangle GetRect() const { return rect; }
    float GetSpeed() const { return speed; }  // 添加这个方法
};

#endif
EOF