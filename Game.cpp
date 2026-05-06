#include "Game.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cstring>
#include <chrono>
#include <thread>
#include <iostream>

Game::Game() : leaderboard(8) {
    srand(time(NULL));
    screenWidth = 1000;
    screenHeight = 600;
    gameAreaWidth = 800;
    
    isLoading = false;
    loadCompleted = false;
    loadingStartTime = 0;
    loadCompleteTime = 0;
    
    InitWindow(screenWidth, screenHeight, "Brick Breaker");
    SetTargetFPS(60);
    InitGame();
}

Game::~Game() {
    CloseWindow();
}

void Game::InitGame() {
    state = STATE_MENU;
    twoPlayerMode = false;
    lives1 = 3;
    lives2 = 3;
    score1 = 0;
    score2 = 0;
    gameStartTime = GetTime();
    playerName = "";
    finalScore = 0;
    powerUpManager.Clear();
    
    balls.clear();
    balls.push_back(Ball(Vector2{(float)gameAreaWidth/2, (float)screenHeight/2}, Vector2{5, 5}, 8, RED));
    paddle1 = Paddle(50, screenHeight - 50, 100, 20, 8, BLUE);
    paddle2 = Paddle(gameAreaWidth - 150, screenHeight - 50, 100, 20, 8, ORANGE);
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
}

void Game::StartAsyncLoad() {
    if (isLoading) return;
    
    isLoading = true;
    loadCompleted = false;
    loadingStartTime = GetTime();
    
    loadFuture = std::async(std::launch::async, [this]() {
        std::this_thread::sleep_for(std::chrono::seconds(3));
        std::lock_guard<std::mutex> lock(loadMutex);
        loadCompleted = true;
        return;
    });
}

void Game::UpdateLoading() {
    if (!isLoading) return;
    
    if (loadFuture.valid() && 
        loadFuture.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready) {
        isLoading = false;
        loadCompleteTime = GetTime();
    }
}

void Game::CheckCollisions() {
    Rectangle rect1 = paddle1.GetRect();
    Rectangle rect2 = paddle2.GetRect();
    std::vector<int> ballsToRemove;
    
    for (int i = 0; i < (int)balls.size(); i++) {
        Ball& ball = balls[i];
        ball.CheckBoundaryCollision(gameAreaWidth, screenHeight);
        Vector2 ballPos = ball.GetPosition();
        
        if (CheckCollisionCircleRec(ballPos, ball.GetRadius(), rect1)) {
            float offset = (ballPos.x - (rect1.x + rect1.width/2)) / (rect1.width/2);
            if (offset > 1) offset = 1;
            if (offset < -1) offset = -1;
            Vector2 vel = ball.GetVelocity();
            vel.x = offset * 5;
            vel.y = -fabs(vel.y);
            ball.SetVelocity(vel);
        }
        
        if (CheckCollisionCircleRec(ballPos, ball.GetRadius(), rect2)) {
            float offset = (ballPos.x - (rect2.x + rect2.width/2)) / (rect2.width/2);
            if (offset > 1) offset = 1;
            if (offset < -1) offset = -1;
            Vector2 vel = ball.GetVelocity();
            vel.x = offset * 5;
            vel.y = -fabs(vel.y);
            ball.SetVelocity(vel);
        }
        
        for (auto& brick : bricks) {
            if (brick.CheckCollision(ballPos, ball.GetRadius())) {
                if (ball.GetVelocity().y > 0) {
                    score1 += brick.GetScoreValue();
                } else {
                    score2 += brick.GetScoreValue();
                }
                Rectangle brickRect = brick.GetRect();
                SpawnPowerUp(brickRect.x + brickRect.width/2, brickRect.y + brickRect.height/2);
                Vector2 vel = ball.GetVelocity();
                vel.y *= -1;
                ball.SetVelocity(vel);
                break;
            }
        }
        
        if (ball.GetPosition().y > screenHeight) {
            ballsToRemove.push_back(i);
            if (ball.GetPosition().x < gameAreaWidth/2) lives1--;
            else lives2--;
        }
    }
    
    for (int i = (int)ballsToRemove.size() - 1; i >= 0; i--) {
        balls.erase(balls.begin() + ballsToRemove[i]);
    }
    
    if (lives1 <= 0 || lives2 <= 0) {
        state = STATE_GAME_OVER;
        finalScore = (score1 > score2) ? score1 : score2;
        return;
    }
    
    if (balls.empty()) {
        balls.push_back(Ball(Vector2{(float)gameAreaWidth/2, (float)screenHeight/2}, Vector2{5, 5}, 8, RED));
        paddle1 = Paddle(50, screenHeight - 50, 100, 20, 8, BLUE);
        paddle2 = Paddle(gameAreaWidth - 150, screenHeight - 50, 100, 20, 8, ORANGE);
    }
    
    for (int i = 0; i < (int)powerUpManager.items.size(); i++) {
        if (CheckCollisionRecs(powerUpManager.items[i].rect, rect1) ||
            CheckCollisionRecs(powerUpManager.items[i].rect, rect2)) {
            PowerUpType type = powerUpManager.items[i].type;
            float duration = (type == POWERUP_EXTEND_PADDLE) ? 10.0f : (type == POWERUP_SLOW_BALL) ? 8.0f : 0.0f;
            float value = (type == POWERUP_EXTEND_PADDLE) ? 1.5f : (type == POWERUP_SLOW_BALL) ? 0.5f : 2.0f;
            powerUpManager.ApplyEffect(type, duration, value);
            if (type == POWERUP_MULTI_BALL) {
                for (int j = 0; j < 2; j++) {
                    float angle = -45 + j * 90;
                    float rad = angle * 3.14159f / 180;
                    float vx = cos(rad) * 5;
                    float vy = -sin(rad) * 5;
                    balls.push_back(Ball(Vector2{rect1.x + rect1.width/2, rect1.y - 10},
                                        Vector2{vx, vy}, 8, RED));
                }
            }
            powerUpManager.items.erase(powerUpManager.items.begin() + i);
            i--;
        }
    }
}

void Game::CheckGameCompletion() {
    bool allGone = true;
    for (const auto& brick : bricks) if (brick.IsActive()) { allGone = false; break; }
    if (allGone) state = STATE_WIN;
}

void Game::UpdatePlaying() {
    paddle1.Update(gameAreaWidth);
    paddle2.Update(gameAreaWidth);
    for (auto& ball : balls) ball.Update();
    CheckCollisions();
    ApplyPowerUpEffects();
    powerUpManager.Update(GetFrameTime());
    CheckGameCompletion();
    UpdateLoading();
}

void Game::UpdateMenu() {
    if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) {
        twoPlayerMode = false;
        state = STATE_PLAYING;
        lives1 = 3; lives2 = 3; score1 = 0; score2 = 0;
        balls.clear();
        balls.push_back(Ball(Vector2{(float)gameAreaWidth/2, (float)screenHeight/2}, Vector2{5, 5}, 8, RED));
        paddle1 = Paddle(50, screenHeight - 50, 100, 20, 8, BLUE);
        paddle2 = Paddle(gameAreaWidth - 150, screenHeight - 50, 100, 20, 8, ORANGE);
        CreateBricks();
        powerUpManager.Clear();
    }
    if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) {
        twoPlayerMode = true;
        state = STATE_PLAYING;
        lives1 = 3; lives2 = 3; score1 = 0; score2 = 0;
        balls.clear();
        balls.push_back(Ball(Vector2{(float)gameAreaWidth/2, (float)screenHeight/2}, Vector2{5, 5}, 8, RED));
        paddle1 = Paddle(50, screenHeight - 50, 100, 20, 8, BLUE);
        paddle2 = Paddle(gameAreaWidth - 150, screenHeight - 50, 100, 20, 8, ORANGE);
        CreateBricks();
        powerUpManager.Clear();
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
    if (IsKeyPressed(KEY_R) && state == STATE_PLAYING) InitGame();
    if (IsKeyPressed(KEY_P) && state == STATE_PLAYING) state = STATE_PAUSED;
    else if (IsKeyPressed(KEY_P) && state == STATE_PAUSED) state = STATE_PLAYING;
    if (IsKeyPressed(KEY_L) && !isLoading && state == STATE_PLAYING) StartAsyncLoad();
    
    switch (state) {
        case STATE_MENU: UpdateMenu(); break;
        case STATE_PLAYING: UpdatePlaying(); break;
        case STATE_ENTER_NAME: UpdateEnterName(); break;
        default: break;
    }
}

void Game::DrawPlaying() const {
    for (const auto& ball : balls) ball.Draw();
    paddle1.Draw();
    paddle2.Draw();
    for (const auto& brick : bricks) brick.Draw();
    powerUpManager.Draw();
}

void Game::DrawMenu() const {
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.85f));
    DrawText("BRICK BREAKER", gameAreaWidth/2 - 150, 150, 40, YELLOW);
    DrawText("Select Mode:", gameAreaWidth/2 - 80, 250, 25, WHITE);
    DrawRectangle(gameAreaWidth/2 - 120, 300, 100, 50, BLUE);
    DrawText("1P", gameAreaWidth/2 - 80, 315, 20, WHITE);
    DrawRectangle(gameAreaWidth/2 + 20, 300, 100, 50, ORANGE);
    DrawText("2P", gameAreaWidth/2 + 60, 315, 20, WHITE);
    DrawText("Press 1 for Single Player", gameAreaWidth/2 - 120, 400, 16, GRAY);
    DrawText("Press 2 for Two Players", gameAreaWidth/2 - 100, 430, 16, GRAY);
}

void Game::DrawPause() const { 
    DrawText("PAUSED", gameAreaWidth/2-60, screenHeight/2, 30, DARKBLUE); 
    DrawText("Press P", gameAreaWidth/2-40, screenHeight/2+40, 20, DARKGRAY); 
}

void Game::DrawGameOver() const { 
    DrawText("GAME OVER", gameAreaWidth/2-70, screenHeight/2-30, 30, RED); 
    DrawText(TextFormat("P1: %d  P2: %d", score1, score2), gameAreaWidth/2-100, screenHeight/2+20, 20, DARKGRAY);
    DrawText("Press R", gameAreaWidth/2-40, screenHeight/2+60, 20, DARKGRAY); 
}

void Game::DrawWin() const { 
    DrawText("ALL BRICKS DESTROYED!", gameAreaWidth/2-140, screenHeight/2-30, 25, GREEN); 
    DrawText(TextFormat("P1: %d  P2: %d", score1, score2), gameAreaWidth/2-100, screenHeight/2+20, 20, YELLOW);
    DrawText("Press R", gameAreaWidth/2-40, screenHeight/2+60, 20, DARKGRAY); 
}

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
    DrawText(TextFormat("P1 Score: %d", score1), 10, 10, 20, BLUE);
    DrawText(TextFormat("P1 Lives: %d", lives1), 10, 40, 20, BLUE);
    DrawText(TextFormat("P2 Score: %d", score2), gameAreaWidth - 150, 10, 20, ORANGE);
    DrawText(TextFormat("P2 Lives: %d", lives2), gameAreaWidth - 150, 40, 20, ORANGE);
    DrawText("R:Restart P:Pause L:Load", gameAreaWidth/2 - 120, 10, 16, DARKGRAY);
    DrawRectangleLines(0, 0, gameAreaWidth, screenHeight, DARKGRAY);
    leaderboard.Draw(screenWidth - 180, 10, 18, 22);
    
    int y = 10 + 22 * 8 + 10;
    if (powerUpManager.HasEffect(POWERUP_EXTEND_PADDLE)) { 
        DrawText("Paddle Extended!", screenWidth - 180, y, 14, GREEN); 
        y += 20; 
    }
    if (powerUpManager.HasEffect(POWERUP_SLOW_BALL)) { 
        DrawText("Ball Slowed!", screenWidth - 180, y, 14, BLUE); 
    }
    
    if (isLoading) {
        float elapsed = GetTime() - loadingStartTime;
        DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.7f));
        DrawText("Loading...", screenWidth/2 - 50, screenHeight/2 - 20, 30, YELLOW);
        DrawText(TextFormat("%.1f / 3.0 seconds", elapsed), screenWidth/2 - 80, screenHeight/2 + 20, 20, WHITE);
    }
    
    if (loadCompleted && !isLoading && GetTime() - loadCompleteTime < 3) {
        DrawText("Load Complete!", screenWidth/2 - 70, screenHeight/2 + 60, 20, GREEN);
    }
}

void Game::Draw() const {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    
    switch (state) {
        case STATE_MENU: DrawMenu(); break;
        case STATE_PLAYING: DrawUI(); DrawPlaying(); break;
        case STATE_PAUSED: DrawUI(); DrawPlaying(); DrawPause(); break;
        case STATE_GAME_OVER: DrawUI(); DrawPlaying(); DrawGameOver(); break;
        case STATE_WIN: DrawUI(); DrawPlaying(); DrawWin(); break;
        case STATE_ENTER_NAME: DrawUI(); DrawPlaying(); DrawEnterName(); break;
    }
    EndDrawing();
}

void Game::Run() { 
    while (!WindowShouldClose()) { 
        Update(); 
        Draw(); 
    } 
}
