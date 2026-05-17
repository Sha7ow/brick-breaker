#ifndef POWERUP_H
#define POWERUP_H

#include "raylib.h"
#include <vector>
#include <cstdlib>
#include <cmath>

// 道具类型
enum PowerUpType {
    POWERUP_EXTEND_PADDLE,
    POWERUP_MULTI_BALL,
    POWERUP_SLOW_BALL
};

// 道具结构
struct PowerUpItem {
    Rectangle rect;
    PowerUpType type;
    Color color;
    bool active;
    float fallSpeed;
    
    PowerUpItem(float x, float y, PowerUpType t, Color col)
        : rect{x - 10, y - 10, 20, 20}, type(t), color(col), active(true), fallSpeed(3.0f) {}
    
    void Update() { rect.y += fallSpeed; }
    
    void Draw() const {
        DrawRectangleRec(rect, color);
        DrawRectangleLinesEx(rect, 2, WHITE);
        const char* icon = (type == POWERUP_EXTEND_PADDLE) ? "E" : 
                          (type == POWERUP_MULTI_BALL) ? "M" : "S";
        DrawText(icon, rect.x + 6, rect.y + 4, 12, BLACK);
    }
};

// 活动效果
struct ActivePowerUp {
    PowerUpType type;
    float remainingTime;
    float value;
    ActivePowerUp(PowerUpType t, float duration, float val)
        : type(t), remainingTime(duration), value(val) {}
};

// ========== 优化：对象池粒子 ==========
struct Particle {
    Vector2 pos;
    Vector2 vel;
    Color color;
    float life;
    bool active;
    
    Particle() : pos{0,0}, vel{0,0}, color{0,0,0,0}, life(0), active(false) {}
    
    void Init(float x, float y, Color col) {
        pos = {x, y};
        vel = {(float)(rand()%100-50)/20, (float)(rand()%100-50)/20};
        color = col;
        life = 20;
        active = true;
    }
    
    bool Update() {
        if (!active) return false;
        pos.x += vel.x;
        pos.y += vel.y;
        life -= 1;
        if (life <= 0) active = false;
        return active;
    }
    
    void Draw() const {
        if (active) {
            DrawCircleV(pos, 3, Fade(color, life/20));
        }
    }
};

// 粒子对象池
class ParticlePool {
private:
    static const int POOL_SIZE = 200;
    Particle particles[POOL_SIZE];
    
public:
    void Spawn(float x, float y, Color color) {
        for (int i = 0; i < POOL_SIZE; i++) {
            if (!particles[i].active) {
                particles[i].Init(x, y, color);
                return;
            }
        }
    }
    
    void Update() {
        for (int i = 0; i < POOL_SIZE; i++) {
            particles[i].Update();
        }
    }
    
    void Draw() const {
        for (int i = 0; i < POOL_SIZE; i++) {
            if (particles[i].active) {
                particles[i].Draw();
            }
        }
    }
    
    void Clear() {
        for (int i = 0; i < POOL_SIZE; i++) {
            particles[i].active = false;
        }
    }
};

// 道具管理器（优化版）
class PowerUpManager {
public:
    std::vector<PowerUpItem> items;
    std::vector<ActivePowerUp> effects;
    ParticlePool particlePool;
    
    void Spawn(float x, float y) {
        int r = rand() % 100;
        PowerUpType type;
        Color color;
        if (r < 33) { type = POWERUP_EXTEND_PADDLE; color = GREEN; }
        else if (r < 66) { type = POWERUP_MULTI_BALL; color = YELLOW; }
        else { type = POWERUP_SLOW_BALL; color = BLUE; }
        
        items.push_back(PowerUpItem(x, y, type, color));
        
        // 使用对象池生成粒子
        for (int i = 0; i < 10; i++) {
            particlePool.Spawn(x + (rand()%20-10), y + (rand()%20-10), color);
        }
    }
    
    void Update(float dt) {
        for (int i = 0; i < (int)items.size(); i++) {
            items[i].Update();
            if (items[i].rect.y > 600) {
                items.erase(items.begin() + i);
                i--;
            }
        }
        
        particlePool.Update();
        
        for (int i = 0; i < (int)effects.size(); i++) {
            effects[i].remainingTime -= dt;
            if (effects[i].remainingTime <= 0) {
                effects.erase(effects.begin() + i);
                i--;
            }
        }
    }
    
    void Draw() const {
        particlePool.Draw();
        for (const auto& item : items) item.Draw();
    }
    
    void ApplyEffect(PowerUpType type, float duration, float value) {
        for (int i = 0; i < (int)effects.size(); i++) {
            if (effects[i].type == type) {
                effects.erase(effects.begin() + i);
                break;
            }
        }
        effects.push_back(ActivePowerUp(type, duration, value));
    }
    
    bool HasEffect(PowerUpType type) const {
        for (const auto& e : effects) {
            if (e.type == type) return true;
        }
        return false;
    }
    
    float GetEffectValue(PowerUpType type) const {
        for (const auto& e : effects) {
            if (e.type == type) return e.value;
        }
        return 1.0f;
    }
    
    void Clear() {
        items.clear();
        effects.clear();
        particlePool.Clear();
    }
};

#endif
