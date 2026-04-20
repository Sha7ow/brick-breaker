#include "raylib.h"
#include <cstdio>

int main() {
    InitWindow(800, 600, "中文测试");
    SetTargetFPS(60);
    
    printf("尝试加载微软雅黑字体...\n");
    Font chineseFont = LoadFont("/mnt/c/Windows/Fonts/msyh.ttc");
    
    if (chineseFont.texture.id != 0) {
        printf("字体加载成功！纹理ID: %d\n", chineseFont.texture.id);
    } else {
        printf("字体加载失败！\n");
        chineseFont = GetFontDefault();
    }
    
    // 准备测试文本
    const char* testText = "中文测试";
    const char* testText2 = "生命: 3";
    
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        // 测试1：使用 DrawText（默认字体）
        DrawText("Test: Hello", 10, 10, 20, RED);
        
        // 测试2：使用 DrawTextEx 加载的字体
        DrawTextEx(chineseFont, testText, (Vector2){ 10, 50 }, 30, 1, BLUE);
        
        // 测试3：加载字体后绘制带数字的文字
        DrawTextEx(chineseFont, testText2, (Vector2){ 10, 100 }, 30, 1, GREEN);
        
        // 测试4：直接绘制中文字符
        DrawTextEx(chineseFont, "游戏结束", (Vector2){ 10, 150 }, 30, 1, RED);
        
        DrawText("Press ESC to exit", 10, 200, 20, DARKGRAY);
        
        EndDrawing();
    }
    
    UnloadFont(chineseFont);
    CloseWindow();
    return 0;
}
