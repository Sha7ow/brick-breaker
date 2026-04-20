#include "Game.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <algorithm>

Game::Game() : leaderboard(8) {
    srand(time(NULL));
    screenWidth = 1000;
    screenHeight = 600;
    gameAreaWidth = 800;
    InitWindow(screenWidth, screenHeight, "Brick Breaker");
    SetTargetFPS(60);
    InitGame();
}

Game::~Game() { CloseWindow(); }

void Game::InitGame() {
    state = STATE_PLAYING;
    lives = 3;
    score = 0;
    gameStartTime = GetTime();
    playerName = "";
    finalScore = 0;
    powerUpManager.Clear();
    
    // 创建初始球
    balls.clear();
    balls.push_back(Ball(Vector2{(float)gameAreaWidth/2, (float)screenHeight/2}, Vector2{5, 5}, 8, RED));
    paddle = Paddle(gameAreaWidth/2 - 50, screenHeight - 50, 100, 20, 8, BLUE);
    CreateBricks();
}

void Game::CreateBricks() {
    bricks.clear();
    int brickWidth = 65, brickHeight = 25, spacing = 6, startX = 30, startY = 80;
    Color colors[] = {RED, ORANGE, YELLOW, GREEN, BLUE};
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 10; col++) {
            float x = startX + col * (brickWidth + spacing);
            float y = startY + row * (brickHeight + spacing);
            int type = ((row == 1 || row == 3) && (rand() % 100 < 30)) ? 1 : 0;
            Color color = type == 1 ? PINK : colors[row];
            bricks.push_back(Brick(x, y, brickWidth, brickHeight, color, type));
        }
    }
}

void Game::SpawnPowerUp(float x, float y) {
    if (rand() % 100 < 30) powerUpManager.Spawn(x, y);
}

void Game::ApplyPowerUpEffects() {
    float speedMul = powerUpManager.GetEffectValue(POWERUP_SLOW_BALL);
    for (auto& ball : balls) {
        Vector2 vel = ball.GetVelocity();
        float currentSpeed = sqrt(vel.x*vel.x + vel.y*vel.y);
        float targetSpeed = 5.0f * speedMul;
        if (currentSpeed > 0) {
            vel.x = vel.x / currentSpeed * targetSpeed;
            vel.y = vel.y / currentSpeed * targetSpeed;
            ball.SetVelocity(vel);
        }
    }
    
    float sizeMul = powerUpManager.GetEffectValue(POWERUP_EXTEND_PADDLE);
    Rectangle rect = paddle.GetRect();
    float originalWidth = 100;
    float newWidth = originalWidth * sizeMul;
    if (fabs(rect.width - newWidth) > 1) {
        float centerX = rect.x + rect.width/2;
        paddle = Paddle(centerX - newWidth/2, rect.y, newWidth, rect.height, 8, BLUE);
    }
}

void Game::CheckCollisions() {
    Rectangle paddleRect = paddle.GetRect();
    
    // 标记掉落的球
    std::vector<int> ballsToRemove;
    
    for (int i = 0; i < (int)balls.size(); i++) {
        Ball& ball = balls[i];
        ball.CheckBoundaryCollision(gameAreaWidth, screenHeight);
        Vector2 ballPos = ball.GetPosition();
        
        // 挡板碰撞
        if (CheckCollisionCircleRec(ballPos, ball.GetRadius(), paddleRect)) {
            float offset = (ballPos.x - (paddleRect.x + paddleRect.width/2)) / (paddleRect.width/2);
            if (offset > 1) offset = 1;
            if (offset < -1) offset = -1;
            Vector2 vel = ball.GetVelocity();
            vel.x = offset * 5;
            vel.y = -fabs(vel.y);
            ball.SetVelocity(vel);
        }
        
        // 砖块碰撞
        for (auto& brick : bricks) {
            if (brick.CheckCollision(ballPos, ball.GetRadius())) {
                score += brick.GetScoreValue();
                Rectangle brickRect = brick.GetRect();
                SpawnPowerUp(brickRect.x + brickRect.width/2, brickRect.y + brickRect.height/2);
                Vector2 vel = ball.GetVelocity();
                vel.y *= -1;
                ball.SetVelocity(vel);
                break;
            }
        }
        
        // 检测掉落（超出屏幕底部）
        if (ball.GetPosition().y > screenHeight) {
            ballsToRemove.push_back(i);
        }
    }
    
    // 移除掉落的球（从后往前删，避免索引问题）
    for (int i = (int)ballsToRemove.size() - 1; i >= 0; i--) {
        int idx = ballsToRemove[i];
        balls.erase(balls.begin() + idx);
    }
    
    // 如果没有球了，处理复活
    if (balls.empty()) {
        lives--;
        if (lives <= 0) {
            // 游戏结束
            finalScore = score;
            state = leaderboard.IsHighScore(finalScore) ? STATE_ENTER_NAME : STATE_GAME_OVER;
        } else {
            // 复活：重置一个球在中间
            balls.push_back(Ball(Vector2{(float)gameAreaWidth/2, (float)screenHeight/2}, Vector2{5, 5}, 8, RED));
            // 重置挡板位置
            paddle = Paddle(gameAreaWidth/2 - 50, screenHeight - 50, 100, 20, 8, BLUE);
            // 清除所有道具效果（可选，让复活后没有道具效果）
            // powerUpManager.ClearAllEffects();
        }
    }
    
    // 道具收集
    for (int i = 0; i < (int)powerUpManager.items.size(); i++) {
        if (CheckCollisionRecs(powerUpManager.items[i].rect, paddleRect)) {
            PowerUpType type = powerUpManager.items[i].type;
            float duration = (type == POWERUP_EXTEND_PADDLE) ? 10.0f : (type == POWERUP_SLOW_BALL) ? 8.0f : 0.0f;
            float value = (type == POWERUP_EXTEND_PADDLE) ? 1.5f : (type == POWERUP_SLOW_BALL) ? 0.5f : 2.0f;
            powerUpManager.ApplyEffect(type, duration, value);
            if (type == POWERUP_MULTI_BALL) {
                for (int j = 0; j < 2; j++) {
                    float angle = -45 + j * 90;
                    float rad = angle * 3.14159f / 180;
                    balls.push_back(Ball(Vector2{paddleRect.x + paddleRect.width/2, paddleRect.y - 10},
                                        Vector2{cos(rad) * 5, -sin(rad) * 5}, 8, RED));
                }
            }
            powerUpManager.items.erase(powerUpManager.items.begin() + i);
            i--;
        }
    }
}

void Game::UpdatePlaying() {
    paddle.Update(gameAreaWidth);
    for (auto& ball : balls) ball.Update();
    CheckCollisions();
    ApplyPowerUpEffects();
    powerUpManager.Update(GetFrameTime());
    CheckGameCompletion();
}

void Game::CheckGameCompletion() {
    bool allGone = true;
    for (const auto& brick : bricks) if (brick.IsActive()) { allGone = false; break; }
    if (allGone) {
        finalScore = score;
        state = leaderboard.IsHighScore(finalScore) ? STATE_ENTER_NAME : STATE_WIN;
    }
}

void Game::UpdateEnterName() {
    int key = GetCharPressed();
    while (key > 0) {
        if ((key >= 32 && key <= 125) && playerName.length() < 12) playerName.push_back((char)key);
        key = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) && playerName.length() > 0) playerName.pop_back();
    if (IsKeyPressed(KEY_ENTER) && playerName.length() > 0) {
        leaderboard.AddEntry(playerName, finalScore);
        InitGame();
    }
    if (IsKeyPressed(KEY_ESCAPE)) InitGame();
}

void Game::Update() {
    if (IsKeyPressed(KEY_R)) InitGame();
    if (IsKeyPressed(KEY_P) && state == STATE_PLAYING) state = STATE_PAUSED;
    else if (IsKeyPressed(KEY_P) && state == STATE_PAUSED) state = STATE_PLAYING;
    
    switch (state) {
        case STATE_PLAYING: UpdatePlaying(); break;
        case STATE_ENTER_NAME: UpdateEnterName(); break;
        default: break;
    }
}

void Game::DrawPlaying() const {
    for (const auto& ball : balls) ball.Draw();
    paddle.Draw();
    for (const auto& brick : bricks) brick.Draw();
    powerUpManager.Draw();
}

void Game::DrawPause() const { DrawText("PAUSED", gameAreaWidth/2-60, screenHeight/2, 30, DARKBLUE); DrawText("Press P", gameAreaWidth/2-40, screenHeight/2+40, 20, DARKGRAY); }
void Game::DrawGameOver() const { DrawText("GAME OVER", gameAreaWidth/2-70, screenHeight/2-30, 30, RED); DrawText("Press R", gameAreaWidth/2-40, screenHeight/2+20, 20, DARKGRAY); }
void Game::DrawWin() const { DrawText("YOU WIN!", gameAreaWidth/2-60, screenHeight/2-30, 30, GREEN); DrawText("Press R", gameAreaWidth/2-40, screenHeight/2+20, 20, DARKGRAY); }

void Game::DrawEnterName() const {
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.8f));
    DrawText("Enter your name:", screenWidth/2-90, screenHeight/2-30, 20, WHITE);
    Rectangle inputBox = {(float)screenWidth/2-100, (float)screenHeight/2, 200, 40};
    DrawRectangleRec(inputBox, Fade(WHITE, 0.2f));
    DrawRectangleLinesEx(inputBox, 2, YELLOW);
    DrawText(playerName.c_str(), screenWidth/2-90, screenHeight/2+8, 24, WHITE);
    DrawText("ENTER confirm", screenWidth/2-70, screenHeight/2+60, 16, LIGHTGRAY);
}

void Game::DrawUI() const {
    // 左上角信息
    DrawText(TextFormat("Lives: %d", lives), 10, 10, 20, RED);
    DrawText(TextFormat("Score: %d", score), 10, 40, 20, DARKGREEN);
    DrawText("R:Restart P:Pause", 10, 70, 16, DARKGRAY);
    
    // 游戏区域边框
    DrawRectangleLines(0, 0, gameAreaWidth, screenHeight, DARKGRAY);
    
    // 排行榜 - 放在右上角
    leaderboard.Draw(screenWidth - 180, 10, 18, 22);
    
    // 道具效果显示 - 放在排行榜下方
    int y = 10 + 22 * 8 + 10;
    if (powerUpManager.HasEffect(POWERUP_EXTEND_PADDLE)) { 
        DrawText("Paddle Extended!", screenWidth - 180, y, 14, GREEN); 
        y += 20; 
    }
    if (powerUpManager.HasEffect(POWERUP_SLOW_BALL)) { 
        DrawText("Ball Slowed!", screenWidth - 180, y, 14, BLUE); 
        y += 20; 
    }
}

void Game::Draw() const {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawUI();
    DrawPlaying();
    switch (state) {
        case STATE_PAUSED: DrawPause(); break;
        case STATE_GAME_OVER: DrawGameOver(); break;
        case STATE_WIN: DrawWin(); break;
        case STATE_ENTER_NAME: DrawEnterName(); break;
        default: break;
    }
    EndDrawing();
}

void Game::Run() { while (!WindowShouldClose()) { Update(); Draw(); } }
