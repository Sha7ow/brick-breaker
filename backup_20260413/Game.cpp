cat > Game.cpp << 'EOF'
#include "Game.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>

Game::Game() 
    : leaderboard(Config::Get().GetNested("leaderboard.max_entries", 8)) {
    
    srand(time(NULL));
    
    screenWidth = Config::Get().GetNested("window.width", 1000);
    screenHeight = Config::Get().GetNested("window.height", 600);
    gameAreaWidth = Config::Get().GetNested("game.game_area_width", 800);
    
    powerUpDropChance = 0.3f;  // 30% 掉落概率
    
    InitWindow(screenWidth, screenHeight, 
               Config::Get().GetNested("window.title", "Brick Breaker").c_str());
    SetTargetFPS(60);
    
    InitGame();
}

Game::~Game() {
    CloseWindow();
    Config::Destroy();
}

void Game::InitGame() {
    state = STATE_PLAYING;
    lives = Config::Get().GetNested("game.lives", 3);
    score = 0;
    gameStartTime = GetTime();
    playerName = "";
    finalScore = 0;
    
    powerUpManager.ClearAllEffects();
    
    float ballRadius = Config::Get().GetNested("game.ball_radius", 8.0f);
    float ballSpeedX = Config::Get().GetNested("game.ball_speed_x", 5.0f);
    float ballSpeedY = Config::Get().GetNested("game.ball_speed_y", 5.0f);
    
    balls.clear();
    balls.push_back(Ball(
        { (float)gameAreaWidth / 2, (float)screenHeight / 2 },
        { ballSpeedX, ballSpeedY },
        ballRadius,
        RED
    ));
    
    float paddleWidth = Config::Get().GetNested("paddle.width", 100.0f);
    float paddleHeight = Config::Get().GetNested("paddle.height", 20.0f);
    float paddleSpeed = Config::Get().GetNested("paddle.speed", 8.0f);
    
    paddle = Paddle(
        (float)gameAreaWidth / 2 - paddleWidth / 2,
        screenHeight - Config::Get().GetNested("paddle.y_offset", 50.0f),
        paddleWidth, paddleHeight,
        paddleSpeed,
        BLUE
    );
    
    CreateBricks();
}

void Game::CreateBricks() {
    bricks.clear();
    
    int brickRows = Config::Get().GetNested("bricks.rows", 5);
    int brickCols = Config::Get().GetNested("bricks.cols", 10);
    int brickWidth = Config::Get().GetNested("bricks.width", 65);
    int brickHeight = Config::Get().GetNested("bricks.height", 25);
    int brickSpacing = Config::Get().GetNested("bricks.spacing", 6);
    int startX = Config::Get().GetNested("bricks.start_x", 30);
    int startY = Config::Get().GetNested("bricks.start_y", 80);
    int specialChance = Config::Get().GetNested("bricks.special_chance", 30);
    
    std::vector<Color> rowColors = { RED, ORANGE, YELLOW, GREEN, BLUE };
    
    for (int row = 0; row < brickRows; row++) {
        for (int col = 0; col < brickCols; col++) {
            float x = startX + col * (brickWidth + brickSpacing);
            float y = startY + row * (brickHeight + brickSpacing);
            
            int brickType = 0;
            if ((row == 1 || row == 3) && GetRandomValue(0, 100) < specialChance) {
                brickType = 1;
            }
            
            Color brickColor = rowColors[row % rowColors.size()];
            if (brickType == 1) {
                brickColor = PINK;
            }
            
            bricks.push_back(Brick(x, y, brickWidth, brickHeight, brickColor, brickType));
        }
    }
}

void Game::ResetBallAndPaddle() {
    float ballRadius = Config::Get().GetNested("game.ball_radius", 8.0f);
    float ballSpeedX = Config::Get().GetNested("game.ball_speed_x", 5.0f);
    float ballSpeedY = Config::Get().GetNested("game.ball_speed_y", 5.0f);
    
    float speedMultiplier = powerUpManager.GetBallSpeedMultiplier();
    
    balls.clear();
    balls.push_back(Ball(
        { (float)gameAreaWidth / 2, (float)screenHeight / 2 },
        { ballSpeedX * speedMultiplier, ballSpeedY * speedMultiplier },
        ballRadius,
        RED
    ));
    
    float paddleWidth = Config::Get().GetNested("paddle.width", 100.0f);
    float paddleHeight = Config::Get().GetNested("paddle.height", 20.0f);
    float paddleSpeed = Config::Get().GetNested("paddle.speed", 8.0f);
    
    float sizeMultiplier = powerUpManager.GetPaddleSizeMultiplier();
    
    paddle = Paddle(
        (float)gameAreaWidth / 2 - (paddleWidth * sizeMultiplier) / 2,
        screenHeight - Config::Get().GetNested("paddle.y_offset", 50.0f),
        paddleWidth * sizeMultiplier, paddleHeight,
        paddleSpeed,
        BLUE
    );
}

void Game::SpawnPowerUp(float x, float y) {
    float randVal = (float)rand() / RAND_MAX;
    
    if (randVal < 0.33f) {
        powerUpManager.SpawnPowerUp(x, y, PowerUpType::EXTEND_PADDLE);
    } else if (randVal < 0.66f) {
        powerUpManager.SpawnPowerUp(x, y, PowerUpType::MULTI_BALL);
    } else {
        powerUpManager.SpawnPowerUp(x, y, PowerUpType::SLOW_BALL);
    }
}

void Game::HandlePowerUpCollection() {
    Rectangle paddleRect = paddle.GetRect();
    
    for (auto it = powerUpManager.activePowerUps.begin(); 
         it != powerUpManager.activePowerUps.end();) {
        
        if (CheckCollisionRecs((*it)->rect, paddleRect)) {
            // 应用效果
            powerUpManager.ApplyEffect((*it)->type, (*it)->effectValue, (*it)->duration);
            
            // 多球效果即时生成新球
            if ((*it)->type == PowerUpType::MULTI_BALL) {
                float ballRadius = Config::Get().GetNested("game.ball_radius", 8.0f);
                Vector2 paddlePos = { paddleRect.x + paddleRect.width/2, paddleRect.y - 10 };
                
                for (int i = 0; i < (int)(*it)->effectValue; i++) {
                    float angle = -60 + i * 60;
                    float rad = angle * 3.14159f / 180;
                    float speed = 5.0f;
                    balls.push_back(Ball(
                        paddlePos,
                        { cos(rad) * speed, -sin(rad) * speed },
                        ballRadius,
                        RED
                    ));
                }
            }
            
            delete *it;
            it = powerUpManager.activePowerUps.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::ApplyPowerUpEffects() {
    // 应用减速效果到所有球
    float speedMultiplier = powerUpManager.GetBallSpeedMultiplier();
    for (auto& ball : balls) {
        Vector2 vel = ball.GetVelocity();
        // 只修改速度大小，保持方向
        float currentSpeed = sqrt(vel.x * vel.x + vel.y * vel.y);
        float targetSpeed = 5.0f * speedMultiplier;
        if (currentSpeed > 0) {
            vel.x = vel.x / currentSpeed * targetSpeed;
            vel.y = vel.y / currentSpeed * targetSpeed;
            ball.SetVelocity(vel);
        }
    }
}

void Game::HandleInput() {
    if (IsKeyPressed(KEY_R)) {
        InitGame();
    }
    
    if (state == STATE_PLAYING && IsKeyPressed(KEY_P)) {
        state = STATE_PAUSED;
    } else if (state == STATE_PAUSED && IsKeyPressed(KEY_P)) {
        state = STATE_PLAYING;
    }
}

void Game::UpdateBalls() {
    for (auto& ball : balls) {
        ball.Update();
        ball.CheckBoundaryCollision(gameAreaWidth, screenHeight);
        HandlePaddleCollision(ball);
        HandleBrickCollision(ball);
        
        // 检查球掉落
        if (ball.GetPosition().y > screenHeight) {
            ball.SetPosition({ -100, -100 });  // 移出屏幕
        }
    }
    
    // 移除掉落的球
    balls.erase(std::remove_if(balls.begin(), balls.end(),
        [](const Ball& b) { return b.GetPosition().y > 600; }),
        balls.end());
    
    // 如果没有球了，失去一条命
    if (balls.empty()) {
        lives--;
        if (lives <= 0) {
            finalScore = score;
            if (leaderboard.IsHighScore(finalScore)) {
                state = STATE_ENTER_NAME;
            } else {
                state = STATE_GAME_OVER;
            }
        } else {
            ResetBallAndPaddle();
        }
    }
}

void Game::UpdatePlaying() {
    paddle.Update(gameAreaWidth);
    
    // 应用道具效果到挡板大小
    float sizeMultiplier = powerUpManager.GetPaddleSizeMultiplier();
    if (sizeMultiplier != 1.0f) {
        Rectangle rect = paddle.GetRect();
        float originalWidth = Config::Get().GetNested("paddle.width", 100.0f);
        float newWidth = originalWidth * sizeMultiplier;
        if (rect.width != newWidth) {
            float centerX = rect.x + rect.width / 2;
            paddle = Paddle(centerX - newWidth / 2, rect.y, newWidth, rect.height, 
                           paddle.GetSpeed(), BLUE);
        }
    }
    
    UpdateBalls();
    powerUpManager.Update(GetFrameTime());
    HandlePowerUpCollection();
    ApplyPowerUpEffects();
    CheckGameCompletion();
}

void Game::HandlePaddleCollision(Ball& ball) {
    Rectangle paddleRect = paddle.GetRect();
    Vector2 ballPos = ball.GetPosition();
    float ballRadius = ball.GetRadius();
    
    if (CheckCollisionCircleRec(ballPos, ballRadius, paddleRect)) {
        float offset = (ballPos.x - (paddleRect.x + paddleRect.width/2)) / (paddleRect.width/2);
        if (offset > 1.0f) offset = 1.0f;
        if (offset < -1.0f) offset = -1.0f;
        
        Vector2 vel = ball.GetVelocity();
        vel.x = offset * 5.0f;
        vel.y = -fabs(vel.y);
        ball.SetVelocity(vel);
    }
}

void Game::HandleBrickCollision(Ball& ball) {
    Vector2 ballPos = ball.GetPosition();
    float ballRadius = ball.GetRadius();
    
    for (auto& brick : bricks) {
        if (brick.CheckCollision(ballPos, ballRadius)) {
            int addScore = brick.GetScoreValue();
            
            if (brick.GetType() == 1) {
                double elapsedTime = GetTime() - gameStartTime;
                double timeFactor = 1.0 - (elapsedTime / 
                    Config::Get().GetNested("scoring.time_factor_decay", 60.0));
                double minFactor = Config::Get().GetNested("scoring.min_time_factor", 0.3);
                if (timeFactor < minFactor) timeFactor = minFactor;
                addScore = (int)(addScore * timeFactor);
                
                int minScore = Config::Get().GetNested("scoring.normal", 10);
                if (addScore < minScore) addScore = minScore;
            }
            score += addScore;
            
            // 道具掉落
            if ((float)rand() / RAND_MAX < powerUpDropChance) {
                SpawnPowerUp(brick.GetRect().x + brick.GetRect().width/2,
                            brick.GetRect().y + brick.GetRect().height/2);
            }
            
            Vector2 vel = ball.GetVelocity();
            vel.y *= -1;
            ball.SetVelocity(vel);
            break;
        }
    }
}

void Game::CheckGameCompletion() {
    bool allGone = true;
    for (const auto& brick : bricks) {
        if (brick.IsActive()) {
            allGone = false;
            break;
        }
    }
    
    if (allGone) {
        finalScore = score;
        if (leaderboard.IsHighScore(finalScore)) {
            state = STATE_ENTER_NAME;
        } else {
            state = STATE_WIN;
        }
    }
}

void Game::UpdateEnterName() {
    int key = GetCharPressed();
    while (key > 0) {
        if ((key >= 32 && key <= 125) && playerName.length() < 12) {
            playerName.push_back((char)key);
        }
        key = GetCharPressed();
    }
    
    if (IsKeyPressed(KEY_BACKSPACE) && playerName.length() > 0) {
        playerName.pop_back();
    }
    
    if (IsKeyPressed(KEY_ENTER) && playerName.length() > 0) {
        leaderboard.AddEntry(playerName, finalScore);
        InitGame();
    }
    
    if (IsKeyPressed(KEY_ESCAPE)) {
        InitGame();
    }
}

void Game::Update() {
    HandleInput();
    
    switch (state) {
        case STATE_PLAYING:
            UpdatePlaying();
            break;
        case STATE_ENTER_NAME:
            UpdateEnterName();
            break;
        default:
            break;
    }
}

void Game::DrawBalls() const {
    for (const auto& ball : balls) {
        ball.Draw();
    }
}

void Game::DrawPlaying() const {
    DrawBalls();
    paddle.Draw();
    for (const auto& brick : bricks) brick.Draw();
    powerUpManager.Draw();
}

void Game::DrawPause() const {
    DrawText("PAUSED", gameAreaWidth / 2 - 60, screenHeight / 2, 30, DARKBLUE);
    DrawText("Press P to continue", gameAreaWidth / 2 - 90, screenHeight / 2 + 40, 20, DARKGRAY);
}

void Game::DrawGameOver() const {
    DrawText("GAME OVER", gameAreaWidth / 2 - 70, screenHeight / 2 - 30, 30, RED);
    DrawText("Press R to restart", gameAreaWidth / 2 - 80, screenHeight / 2 + 20, 20, DARKGRAY);
}

void Game::DrawWin() const {
    DrawText("YOU WIN!", gameAreaWidth / 2 - 60, screenHeight / 2 - 30, 30, GREEN);
    DrawText("Press R to restart", gameAreaWidth / 2 - 80, screenHeight / 2 + 20, 20, DARKGRAY);
}

void Game::DrawEnterName() const {
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.8f));
    
    DrawText(TextFormat("Congratulations! Rank: #%d", 
             (int)(leaderboard.GetEntries().size() + 1)), 
             screenWidth / 2 - 150, screenHeight / 2 - 80, 24, YELLOW);
    DrawText("Enter your name (3-12 characters):", 
             screenWidth / 2 - 180, screenHeight / 2 - 30, 20, WHITE);
    
    Rectangle inputBox = { (float)screenWidth / 2 - 100, (float)screenHeight / 2, 200, 40 };
    DrawRectangleRec(inputBox, Fade(WHITE, 0.2f));
    DrawRectangleLinesEx(inputBox, 2, YELLOW);
    
    DrawText(playerName.c_str(), screenWidth / 2 - 90, screenHeight / 2 + 8, 24, WHITE);
    
    if ((int)(GetTime() * 0.5f) % 2 == 0) {
        int cursorX = screenWidth / 2 - 90 + MeasureText(playerName.c_str(), 24);
        DrawRectangle(cursorX, screenHeight / 2 + 8, 2, 24, WHITE);
    }
    
    DrawText("Press ENTER to confirm  ESC to cancel", 
             screenWidth / 2 - 170, screenHeight / 2 + 60, 16, LIGHTGRAY);
}

void Game::DrawUI() const {
    DrawText(TextFormat("Lives: %d", lives), 10, 10, 20, RED);
    DrawText(TextFormat("Score: %d", score), 10, 40, 20, DARKGREEN);
    DrawText("R: Restart  P: Pause", screenWidth - 370, 10, 16, DARKGRAY);
    DrawRectangleLines(0, 0, gameAreaWidth, screenHeight, DARKGRAY);
    leaderboard.Draw(screenWidth - 180, 80, 18, 22);
    
    // 显示活动效果
    int yOffset = 80;
    if (powerUpManager.IsPaddleExtended()) {
        DrawText("Paddle Extended!", screenWidth - 180, yOffset, 14, GREEN);
        yOffset += 20;
    }
    if (powerUpManager.IsBallSlowed()) {
        DrawText("Ball Slowed!", screenWidth - 180, yOffset, 14, BLUE);
        yOffset += 20;
    }
}

void Game::Draw() const {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    
    DrawUI();
    DrawPlaying();
    
    switch (state) {
        case STATE_PAUSED:
            DrawPause();
            break;
        case STATE_GAME_OVER:
            DrawGameOver();
            break;
        case STATE_WIN:
            DrawWin();
            break;
        case STATE_ENTER_NAME:
            DrawEnterName();
            break;
        default:
            break;
    }
    
    EndDrawing();
}

void Game::Run() {
    while (!WindowShouldClose()) {
        Update();
        Draw();
    }
}
EOF