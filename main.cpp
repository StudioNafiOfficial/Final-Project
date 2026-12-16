#include <iostream>
#include "raylib.h"
#include "functions.cpp"
using namespace std;

#define MAX_INPUT_CHARS     9

bool inputscr = true;
bool loading = false;
bool mainscr = false;

void inputKeyPress(char inputText[], int& letterCount, Rectangle& textBox, bool& mouseOnText, int& framesCounter);

int main() {

    const int screenWidth = 1440;
    const int screenHeight = 1080;

    vector<string> bookASCII = getAscii("resources/text/book.txt");

    for (string line : bookASCII) {
        cout << line << endl;
    }

    InitWindow(screenWidth, screenHeight, "Entering Text");
    SetTargetFPS(60);

    Font consola = LoadFontEx("resources/font/consola.ttf", 50, 0, 250);
    SetTextureFilter(consola.texture, TEXTURE_FILTER_BILINEAR);



    //========== INPUT SCR

    char inputText[MAX_INPUT_CHARS + 1] = "\0"; // we factor in an extra space for null terminator
    int letterCount = 0;

    Rectangle textBox = {screenWidth * .5 - ((screenWidth * .25)/2), screenHeight * .25 - ((screenHeight * .1)/2), screenWidth * .25, screenHeight * .1};
    bool mouseOnText = false;

    int framesCounter = 0;


    //================================================== WINDOW ================================
    while (!WindowShouldClose()) {
        
        if (inputscr && !loading && !mainscr) {
            inputKeyPress(inputText, letterCount, textBox, mouseOnText, framesCounter);
        } else if (!inputscr && loading && !mainscr) {

        } else if (!inputscr && !loading && mainscr) {

        } else {
            cout << "\n\n\nERROR\n\n\n";
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);
                if (inputscr && !loading && !mainscr) {
                    
                } else if (!inputscr && loading && !mainscr) {

                } else if (!inputscr && !loading && mainscr) {

                } else {
                    cout << "\n\n\nERROR\n\n\n";
                }

        EndDrawing();
    }
}


//apparently you cannot reference arrays, passing them into functions already passes their memory address apparently.
void inputKeyPress(char inputText[], int& letterCount, Rectangle& textBox, bool& mouseOnText, int& framesCounter) {
    if (CheckCollisionPointRec(GetMousePosition(), textBox)) {
        mouseOnText = true;
    } else {
        mouseOnText = false;
    }

    if (mouseOnText) {
        SetMouseCursor(MOUSE_CURSOR_IBEAM);
        int key = GetCharPressed();
        while (key > 0) { 
            if ((key >= 32) && (key <= 125) && (letterCount < MAX_INPUT_CHARS)) { 
                inputText[letterCount] = (char) key;
                inputText[letterCount+1] = '\0'; 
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

    } else {
        SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    }

    if (mouseOnText) {
        framesCounter++;
    } else {
        framesCounter = 0;
    }  
}