#include "raylib.h"
#include <cstdio>

int main() {
    InitWindow(800, 600, "字体测试");
    
    // 使用之前成功过的字体路径
    Font testFont = LoadFont("/usr/share/fonts/truetype/wqy/wqy-microhei.ttc");
    
    if (testFont.texture.id != 0) {
        printf("SUCCESS: 字体加载成功！\n");
    } else {
        printf("FAILED: 字体加载失败\n");
    }
    
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTextEx(testFont, "测试中文", (Vector2){ 100, 100 }, 30, 1, RED);
        EndDrawing();
    }
    
    UnloadFont(testFont);
    CloseWindow();
    return 0;
}
