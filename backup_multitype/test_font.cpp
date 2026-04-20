#include "raylib.h"
#include <cstdio>

int main() {
    InitWindow(800, 600, "字体测试");
    SetTargetFPS(60);
    
    // 测试文泉驿微米黑
    Font chineseFont = LoadFont("/usr/share/fonts/truetype/wqy/wqy-microhei.ttc");
    
    if (chineseFont.texture.id != 0) {
        printf("文泉驿字体加载成功！\n");
    } else {
        printf("文泉驿字体加载失败\n");
        chineseFont = GetFontDefault();
    }
    
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        DrawTextEx(chineseFont, "中文测试成功！", (Vector2){ 100, 100 }, 30, 1, BLUE);
        DrawTextEx(chineseFont, "生命: 3", (Vector2){ 100, 150 }, 30, 1, GREEN);
        DrawTextEx(chineseFont, "游戏结束", (Vector2){ 100, 200 }, 30, 1, RED);
        DrawText("Press ESC to exit", 10, 10, 20, DARKGRAY);
        
        EndDrawing();
    }
    
    UnloadFont(chineseFont);
    CloseWindow();
    return 0;
}
