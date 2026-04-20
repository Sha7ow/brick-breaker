#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "ball.h"
#include "paddle.h"
#include "brick.h"
#include "leaderboard.h"
#include "PowerUp.h"
#include <vector>
#include <string>

enum GameState { STATE_PLAYING, STATE_PAUSED, STATE_GAME_OVER, STATE_WIN, STATE_ENTER_NAME };

class Game {
private:
    int screenWidth, screenHeight, gameAreaWidth;
    std::vector<Ball> balls;
    Paddle paddle;
    std::vector<Brick> bricks;
    Leaderboard leaderboard;
    PowerUpManager powerUpManager;
    GameState state;
    int lives, score, finalScore;
    double gameStartTime;
    std::string playerName;
    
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
    void CheckCollisions();
    void CheckGameCompletion();
    void SpawnPowerUp(float x, float y);
    void ApplyPowerUpEffects();
    
public:
    Game();
    ~Game();
    void Run();
    void Update();
    void Draw() const;
};

#endif
