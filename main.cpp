#include <iostream>
#include "raylib.h"
using namespace std;

int main() {

    cout << "Hello world!";

    InitWindow(1000, 800, "Final");
    SetTargetFPS(30);

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(BLACK);
            DrawText("Hello world!", 40, 40, 24, WHITE);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}