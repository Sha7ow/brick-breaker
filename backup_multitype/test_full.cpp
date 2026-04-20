#include "raylib.h"
#include <cstdio>

int main() {
    InitWindow(800, 600, "完整中文测试");
    SetTargetFPS(60);
    
    // 所有需要的中文字符
    const char* allText = "生命得分重开暂停游戏暂停按继续游戏结束恭喜通关按重新开始";
    int codepointCount = 0;
    int* codepoints = LoadCodepoints(allText, &codepointCount);
    printf("需要加载 %d 个字符\n", codepointCount);
    
    // 加载字体并指定字符集
    Font chineseFont = LoadFontEx("fonts/SourceHanSansSC-Regular.otf", 32, codepoints, codepointCount);
    
    if (chineseFont.texture.id != 0) {
        printf("字体加载成功！实际加载 %d 个字符\n", chineseFont.glyphCount);
    } else {
        printf("字体加载失败\n");
        chineseFont = GetFontDefault();
    }
    
    UnloadCodepoints(codepoints);
    
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        // 显示所有文字
        DrawTextEx(chineseFont, "生命: 3", (Vector2){ 50, 50 }, 30, 1, RED);
        DrawTextEx(chineseFont, "得分: 100", (Vector2){ 50, 100 }, 30, 1, GREEN);
        DrawTextEx(chineseFont, "游戏暂停", (Vector2){ 50, 150 }, 30, 1, BLUE);
        DrawTextEx(chineseFont, "游戏结束", (Vector2){ 50, 200 }, 30, 1, DARKGRAY);
        DrawTextEx(chineseFont, "恭喜通关！", (Vector2){ 50, 250 }, 30, 1, ORANGE);
        DrawTextEx(chineseFont, "按 R 重新开始", (Vector2){ 50, 300 }, 25, 1, PURPLE);
        DrawTextEx(chineseFont, "按 P 暂停", (Vector2){ 50, 350 }, 25, 1, BROWN);
        
        EndDrawing();
    }
    
    UnloadFont(chineseFont);
    CloseWindow();
    return 0;
}
