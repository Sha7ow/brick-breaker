cat > PowerUp.h << 'EOF'
#ifndef POWERUP_H
#define POWERUP_H

#include "raylib.h"
#include <string>
#include <vector>
#include <map>
#include <algorithm>

// 道具类型枚举
enum class PowerUpType {
    EXTEND_PADDLE,  // 加长挡板
    MULTI_BALL,     // 多球
    SLOW_BALL       // 减速球
};

// 道具结构体
struct PowerUp {
    int id;
    PowerUpType type;
    std::string name;
    Rectangle rect;
    Color color;
    float duration;      // 持续时间（0表示永久/即时生效）
    float effectValue;   // 效果数值
    float fallSpeed;
    bool active;
    
    PowerUp() : id(0), duration(0), effectValue(0), fallSpeed(3), active(true) {}
};

// 活动效果（记录正在生效的道具）
struct ActiveEffect {
    PowerUpType type;
    float remainingTime;
    float effectValue;
    
    ActiveEffect(PowerUpType t, float duration, float value) 
        : type(t), remainingTime(duration), effectValue(value) {}
};

// 粒子结构体
struct Particle {
    Vector2 position;
    Vector2 velocity;
    Color color;
    float size;
    float life;
    float maxLife;
    
    Particle(Vector2 pos, Vector2 vel, Color col, float sz, float lifeTime)
        : position(pos), velocity(vel), color(col), size(sz), life(lifeTime), maxLife(lifeTime) {}
    
    bool Update() {
        position.x += velocity.x;
        position.y += velocity.y;
        life -= 1.0f;
        return life > 0;
    }
    
    void Draw() const {
        float alpha = life / maxLife;
        Color drawColor = { color.r, color.g, color.b, (unsigned char)(color.a * alpha) };
        DrawCircleV(position, size, drawColor);
    }
};

// 道具工厂接口
class PowerUpFactory {
public:
    virtual PowerUp* CreatePowerUp(float x, float y) = 0;
    virtual ~PowerUpFactory() {}
};

// 具体工厂类声明
class ExtendPaddleFactory : public PowerUpFactory {
public:
    PowerUp* CreatePowerUp(float x, float y) override;
};

class MultiBallFactory : public PowerUpFactory {
public:
    PowerUp* CreatePowerUp(float x, float y) override;
};

class SlowBallFactory : public PowerUpFactory {
public:
    PowerUp* CreatePowerUp(float x, float y) override;
};

// 道具管理器
class PowerUpManager {
public:
    std::vector<PowerUp*> activePowerUps;
    std::vector<ActiveEffect> currentEffects;
    std::vector<Particle> particles;
    
private:
    float fallSpeed;
    int particleCount;
    std::map<PowerUpType, PowerUpFactory*> factories;
    
public:
    PowerUpManager();
    ~PowerUpManager();
    
    void Init();
    void Update(float deltaTime);
    void Draw() const;
    void SpawnPowerUp(float x, float y, PowerUpType type);
    void ApplyEffect(PowerUpType type, float value, float duration);
    void UpdateEffects(float deltaTime);
    void UpdateParticles(float deltaTime);
    
    // 效果查询
    bool IsPaddleExtended() const;
    float GetPaddleSizeMultiplier() const;
    bool IsBallSlowed() const;
    float GetBallSpeedMultiplier() const;
    
    // 清理
    void ClearAllEffects();
};

#endif
EOF