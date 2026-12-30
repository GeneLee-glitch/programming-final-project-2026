#include"raylib.h"

int main(void) {
    InitWindow(800, 600, "Snake");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawRectangle(100, 100, 20, 20, GREEN);  // 畫一節蛇身
        EndDrawing();
    }
    CloseWindow();
    return 0;
}