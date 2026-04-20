cat > PowerUp.cpp << 'EOF'
#include "PowerUp.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

// ========== 具体工厂实现 ==========
PowerUp* ExtendPaddleFactory::CreatePowerUp(float x, float y) {
    PowerUp* p = new PowerUp();
    p->type = PowerUpType::EXTEND_PADDLE;
    p->name = "Paddle Extender";
    p->rect = { x - 10, y - 10, 20, 20 };
    p->color = GREEN;
    p->duration = 10.0f;
    p->effectValue = 1.5f;
    p->fallSpeed = 3.0f;
    return p;
}

PowerUp* MultiBallFactory::CreatePowerUp(float x, float y) {
    PowerUp* p = new PowerUp();
    p->type = PowerUpType::MULTI_BALL;
    p->name = "Multi Ball";
    p->rect = { x - 10, y - 10, 20, 20 };
    p->color = YELLOW;
    p->duration = 0.0f;  // 即时生效
    p->effectValue = 2;   // 增加2个球
    p->fallSpeed = 3.0f;
    return p;
}

PowerUp* SlowBallFactory::CreatePowerUp(float x, float y) {
    PowerUp* p = new PowerUp();
    p->type = PowerUpType::SLOW_BALL;
    p->name = "Slow Ball";
    p->rect = { x - 10, y - 10, 20, 20 };
    p->color = BLUE;
    p->duration = 8.0f;
    p->effectValue = 0.5f;  // 速度减半
    p->fallSpeed = 3.0f;
    return p;
}

// ========== 道具管理器实现 ==========
PowerUpManager::PowerUpManager() {
    fallSpeed = 3.0f;
    particleCount = 10;
    Init();
}

PowerUpManager::~PowerUpManager() {
    for (auto& p : activePowerUps) {
        delete p;
    }
    activePowerUps.clear();
    
    for (auto& pair : factories) {
        delete pair.second;
    }
    factories.clear();
}

void PowerUpManager::Init() {
    factories[PowerUpType::EXTEND_PADDLE] = new ExtendPaddleFactory();
    factories[PowerUpType::MULTI_BALL] = new MultiBallFactory();
    factories[PowerUpType::SLOW_BALL] = new SlowBallFactory();
}

void PowerUpManager::SpawnPowerUp(float x, float y, PowerUpType type) {
    if (factories.find(type) != factories.end()) {
        PowerUp* powerup = factories[type]->CreatePowerUp(x, y);
        activePowerUps.push_back(powerup);
        
        // 创建掉落光晕粒子
        for (int i = 0; i < particleCount; i++) {
            Vector2 pos = { x + (rand() % 20 - 10), y + (rand() % 20 - 10) };
            Vector2 vel = { (rand() % 100 - 50) / 50.0f, (rand() % 100 - 50) / 50.0f };
            particles.push_back(Particle(pos, vel, powerup->color, 3, 20));
        }
    }
}

void PowerUpManager::ApplyEffect(PowerUpType type, float value, float duration) {
    // 检查是否已有同类型效果，刷新时间
    for (auto& effect : currentEffects) {
        if (effect.type == type) {
            effect.remainingTime = duration;
            effect.effectValue = value;
            return;
        }
    }
    currentEffects.push_back(ActiveEffect(type, duration, value));
}

void PowerUpManager::UpdateEffects(float deltaTime) {
    for (auto it = currentEffects.begin(); it != currentEffects.end();) {
        it->remainingTime -= deltaTime;
        if (it->remainingTime <= 0) {
            it = currentEffects.erase(it);
        } else {
            ++it;
        }
    }
}

void PowerUpManager::UpdateParticles(float deltaTime) {
    for (auto it = particles.begin(); it != particles.end();) {
        if (!it->Update()) {
            it = particles.erase(it);
        } else {
            ++it;
        }
    }
}

void PowerUpManager::Update(float deltaTime) {
    UpdateEffects(deltaTime);
    UpdateParticles(deltaTime);
    
    // 更新下落道具
    for (auto it = activePowerUps.begin(); it != activePowerUps.end();) {
        (*it)->rect.y += fallSpeed;
        if ((*it)->rect.y > 600) {  // 超出屏幕
            delete *it;
            it = activePowerUps.erase(it);
        } else {
            ++it;
        }
    }
}

void PowerUpManager::Draw() const {
    // 绘制粒子（光晕效果）
    for (const auto& p : particles) {
        p.Draw();
    }
    
    // 绘制道具
    for (const auto& p : activePowerUps) {
        // 绘制光晕
        for (int i = 0; i < 3; i++) {
            float alpha = 0.3f - i * 0.1f;
            Color glowColor = { p->color.r, p->color.g, p->color.b, (unsigned char)(255 * alpha) };
            DrawCircleV({ p->rect.x + p->rect.width/2, p->rect.y + p->rect.height/2 }, 
                        15 + i * 5, glowColor);
        }
        DrawRectangleRec(p->rect, p->color);
        DrawRectangleLinesEx(p->rect, 2, WHITE);
        
        // 显示道具图标文字
        const char* icon = "?";
        switch (p->type) {
            case PowerUpType::EXTEND_PADDLE: icon = "E"; break;
            case PowerUpType::MULTI_BALL: icon = "M"; break;
            case PowerUpType::SLOW_BALL: icon = "S"; break;
        }
        DrawText(icon, p->rect.x + 6, p->rect.y + 4, 12, BLACK);
    }
}

bool PowerUpManager::IsPaddleExtended() const {
    for (const auto& e : currentEffects) {
        if (e.type == PowerUpType::EXTEND_PADDLE) return true;
    }
    return false;
}

float PowerUpManager::GetPaddleSizeMultiplier() const {
    for (const auto& e : currentEffects) {
        if (e.type == PowerUpType::EXTEND_PADDLE) return e.effectValue;
    }
    return 1.0f;
}

bool PowerUpManager::IsBallSlowed() const {
    for (const auto& e : currentEffects) {
        if (e.type == PowerUpType::SLOW_BALL) return true;
    }
    return false;
}

float PowerUpManager::GetBallSpeedMultiplier() const {
    for (const auto& e : currentEffects) {
        if (e.type == PowerUpType::SLOW_BALL) return e.effectValue;
    }
    return 1.0f;
}

void PowerUpManager::ClearAllEffects() {
    currentEffects.clear();
}
EOF