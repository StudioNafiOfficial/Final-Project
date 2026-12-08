#include <iostream>
#include "raylib.h"
using namespace std;

// Looking at: https://www.raylib.com/examples/text/loader.html?name=text_input_box

#define MAX_INPUT_CHARS     9

int main() {

    cout << "Hello world!";

    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Entering Text");
    SetTargetFPS(30);

    char inputText[MAX_INPUT_CHARS + 1] = "\0"; // we factor in an extra space for null terminator
    int letterCount = 0;

    Rectangle textBox = {screenWidth/2.0f - 100, 180, 225, 50};
    bool mouseOnText = false;

    int framesCounter = 0;

    bool shouldExit = false; 

    while (!WindowShouldClose() && !shouldExit) {

        if (CheckCollisionPointRec(GetMousePosition(), textBox)) {
            mouseOnText = true;
        } else {
            mouseOnText = false;
        }

        if (mouseOnText) {
            SetMouseCursor(MOUSE_CURSOR_IBEAM);
            int key = GetCharPressed(); // getting our key input
            while (key > 0) { // check if more characters have been pressed in the same frame
                if ((key >= 32) && (key <= 125) && (letterCount < MAX_INPUT_CHARS)) { // check if its specifically the keys we want to look at, and below our limit
                    inputText[letterCount] = (char) key;
                    inputText[letterCount+1] = '\0'; // null terminator
                    letterCount++;
                }
                key = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE)) {
                letterCount--;
                if (letterCount < 0) {
                    letterCount = 0;
                }
                inputText[letterCount] = '\0';
            }
            if (IsKeyPressed(KEY_ENTER)) {
                shouldExit = true;
            }
        } else {
            SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        }

        if (mouseOnText) {
            framesCounter++;
        } else {
            framesCounter = 0;
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("PLACE MOUSE OVER INPUT BOX!", 240, 140, 20, GRAY);
            DrawRectangleRec(textBox, LIGHTGRAY);
            if (mouseOnText) {
                DrawRectangleLines((int) textBox.x, (int) textBox.y, (int) textBox.width, (int) textBox.height, RED);
            } else {
                DrawRectangleLines((int) textBox.x, (int) textBox.y, (int) textBox.width, (int) textBox.height, RED);
            }
            DrawText(inputText, (int) textBox.x+5, (int) textBox.y+8, 40, MAROON);

            DrawText(TextFormat("INPUT CHARS: %i/%i", letterCount, MAX_INPUT_CHARS), 315, 250, 20, DARKGRAY);

            if (mouseOnText) {
                if (letterCount < MAX_INPUT_CHARS) {
                    if (((framesCounter/20)%2) == 0) {
                        DrawText("_", (int) textBox.x + 8 + MeasureText(inputText, 40), (int) textBox.y + 12, 40, MAROON);
                    }
                }
            }

        EndDrawing();
    }

    CloseWindow();

    cout << inputText;

    return 0;
}

// not in use
bool IsAnyKeyPressed() {
    bool keyPressed = false;
    int key = GetKeyPressed();
    if ((key >= 32) && (key <= 126)) {
        keyPressed = true;
    }
    return keyPressed;
}