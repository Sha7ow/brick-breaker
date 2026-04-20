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

// 粒子特效
struct Particle {
    Vector2 pos;
    Vector2 vel;
    Color color;
    float life;
    
    Particle(float x, float y, Color col)
        : pos{x, y}, vel{(float)(rand()%100-50)/20, (float)(rand()%100-50)/20}, color(col), life(20) {}
    
    bool Update() {
        pos.x += vel.x;
        pos.y += vel.y;
        life -= 1;
        return life > 0;
    }
    
    void Draw() const { DrawCircleV(pos, 3, Fade(color, life/20)); }
};

// 道具管理器
class PowerUpManager {
public:
    std::vector<PowerUpItem> items;
    std::vector<ActivePowerUp> effects;
    std::vector<Particle> particles;
    
    void Spawn(float x, float y) {
        int r = rand() % 100;
        PowerUpType type;
        Color color;
        if (r < 33) { type = POWERUP_EXTEND_PADDLE; color = GREEN; }
        else if (r < 66) { type = POWERUP_MULTI_BALL; color = YELLOW; }
        else { type = POWERUP_SLOW_BALL; color = BLUE; }
        
        items.push_back(PowerUpItem(x, y, type, color));
        for (int i = 0; i < 10; i++) {
            particles.push_back(Particle(x + (rand()%20-10), y + (rand()%20-10), color));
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
        for (int i = 0; i < (int)particles.size(); i++) {
            if (!particles[i].Update()) {
                particles.erase(particles.begin() + i);
                i--;
            }
        }
        for (int i = 0; i < (int)effects.size(); i++) {
            effects[i].remainingTime -= dt;
            if (effects[i].remainingTime <= 0) {
                effects.erase(effects.begin() + i);
                i--;
            }
        }
    }
    
    void Draw() const {
        for (const auto& p : particles) p.Draw();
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
        particles.clear();
    }
};

#endif
