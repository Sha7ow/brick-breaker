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
#include <future>
#include <mutex>

enum GameState {
    STATE_MENU,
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
    
    std::vector<Ball> balls;
    Paddle paddle1;
    Paddle paddle2;
    std::vector<Brick> bricks;
    Leaderboard leaderboard;
    PowerUpManager powerUpManager;
    
    GameState state;
    int lives1, lives2;
    int score1, score2;
    double gameStartTime;
    
    std::string playerName;
    int finalScore;
    bool twoPlayerMode;
    
    // 异步加载相关
    std::future<void> loadFuture;
    std::mutex loadMutex;
    bool isLoading;
    bool loadCompleted;
    float loadingStartTime;
    float loadCompleteTime;
    
    void InitGame();
    void UpdatePlaying();
    void UpdateMenu();
    void UpdateEnterName();
    void UpdateLoading();
    void DrawPlaying() const;
    void DrawMenu() const;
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
    void StartAsyncLoad();
    
public:
    Game();
    ~Game();
    void Run();
    void Update();
    void Draw() const;
};

#endif
