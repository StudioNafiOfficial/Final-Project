//                                      ===================== TEST FILE =====================


#include <iostream>
#include "raylib.h"
#include "functions.cpp"
using namespace std;

// Looking at: https://www.raylib.com/examples/text/loader.html?name=text_input_box

#define MAX_INPUT_CHARS     9

int main() {

    cout << "Hello world!\n";

    const int screenWidth = 1440;
    const int screenHeight = 1080;
    
    vector<string> bookASCII = getAscii("resources/text/book.txt");

    for (string line : bookASCII) {
        cout << line << endl;
    }

    InitWindow(screenWidth, screenHeight, "Entering Text");
    SetTargetFPS(60);
    
    //LoadFontEx loads the font, default font size, and range of characters from 0 to 250
    Font consola = LoadFontEx("resources/font/consola.ttf", 50, 0, 250);
    SetTextureFilter(consola.texture, TEXTURE_FILTER_BILINEAR);

    char inputText[MAX_INPUT_CHARS + 1] = "\0"; // we factor in an extra space for null terminator
    int letterCount = 0;

    Rectangle textBox = {screenWidth * .5 - ((screenWidth * .25)/2), screenHeight * .25 - ((screenHeight * .1)/2), screenWidth * .25, screenHeight * .1};
    bool mouseOnText = false;

    int framesCounter = 0;

    bool shouldExit = false; 

    while (!WindowShouldClose()) {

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
            // if (IsKeyPressed(KEY_ESCAPE)) {
            //     shouldExit = true;
            // }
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
            DrawText("PLACE MOUSE OVER INPUT BOX!", screenWidth * .5 - (MeasureText("PLACE MOUSE OVER INPUT BOX!", 20)/2), screenHeight * .2 - 20, 20, GRAY);
            DrawRectangleRec(textBox, LIGHTGRAY);
            
            //============ascii
            for (int i = 0; i < bookASCII.size(); i++) {
                // MeasureTextEx returns a vector (x,y) of size of font
                DrawTextEx(consola, bookASCII.at(i).c_str(), {static_cast<float>(screenWidth/2.0f) - MeasureTextEx(consola, "   /         /,", 50, 0).x/2, static_cast<float>(screenHeight * .35f + (i * 58))}, 50.0f, 0.0f, BLACK);
            }


            //=====
            if (mouseOnText) {
                DrawRectangleLines((int) textBox.x, (int) textBox.y, (int) textBox.width, (int) textBox.height, BLACK);
            } else {
                DrawRectangleLines((int) textBox.x, (int) textBox.y, (int) textBox.width, (int) textBox.height, BLACK);
            }
            DrawText(inputText, (int) textBox.x+9, (int) textBox.y+28, 64, BLACK);

            DrawText(TextFormat("INPUT CHARS: %i/%i", letterCount, MAX_INPUT_CHARS), screenWidth * .5 - MeasureText("INPUT CHARS: 0/9", 20)/2, screenHeight * .3, 20, DARKGRAY);

            if (mouseOnText) {
                if (letterCount < MAX_INPUT_CHARS) {
                    if (((framesCounter/20)%2) == 0) {
                        DrawText("_", (int) textBox.x + 8 + MeasureText(inputText, 72), (int) textBox.y + 45, 72, BLACK);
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




//  cmake -B build -G "MinGW Makefiles" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
//  cmake --build build
//  .\build\main.exe