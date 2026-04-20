cat > Game.h << 'EOF'
#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "ball.h"
#include "paddle.h"
#include "brick.h"
#include "leaderboard.h"
#include "Config.h"
#include "PowerUp.h"
#include <vector>
#include <string>

enum GameState {
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER,
    STATE_WIN,
    STATE_ENTER_NAME
};

class Game {
private:
    int screenWidth;
    int screenHeight;
    int gameAreaWidth;
    
    std::vector<Ball> balls;  // 改为多球支持
    Paddle paddle;
    std::vector<Brick> bricks;
    Leaderboard leaderboard;
    PowerUpManager powerUpManager;
    
    GameState state;
    int lives;
    int score;
    double gameStartTime;
    
    std::string playerName;
    int finalScore;
    
    // 道具掉落相关
    float powerUpDropChance;
    
    void InitGame();
    void UpdatePlaying();
    void UpdateEnterName();
    void DrawPlaying() const;
    void DrawPause() const;
    void DrawGameOver() const;
    void DrawWin() const;
    void DrawEnterName() const;
    void DrawUI() const;
    void CreateBricks();
    void HandlePaddleCollision(Ball& ball);
    void HandleBrickCollision(Ball& ball);
    void CheckGameCompletion();
    void ResetBallAndPaddle();
    void SpawnPowerUp(float x, float y);
    void HandlePowerUpCollection();
    void UpdateBalls();
    void DrawBalls() const;
    void ApplyPowerUpEffects();
    
public:
    Game();
    ~Game();
    void Run();
    void HandleInput();
    void Update();
    void Draw() const;
};

#endif
EOF