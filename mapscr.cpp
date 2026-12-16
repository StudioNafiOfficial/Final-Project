//                                      ===================== TEST FILE =====================


#include <iostream>
#include "raylib.h"
#include <vector>
using namespace std;

int main() {
    const int CH = 125;
    // const int CW = 125;
    // cout << "Hello world!\n";

    // true map layout
    vector<vector<char>> worldMap = {
        {'C', 'C', 'C', 'C', 'C'},
        {'X', 'X', 'X', 'X', 'X'},
        {'X', 'X', 'X', 'X', 'X'},
        {'X', 'X', 'X', 'X', 'X'},
        {'D', 'D', 'X', 'X', 'D'}
    };

    // unexplored map starts with '?' in every cell
    vector<vector<char>> revealedMap(
        worldMap.size(),
        vector<char>(worldMap[0].size(), '?')
    );

    int rows = (int)worldMap.size();
    int cols = (int)worldMap[0].size();
    int totalCells = rows * cols;
    int nextCellIndex = 0; // tracks which cell to reveal next on SPACE

    int screenWidth = 1440;
    int screenHeight = 1080;

    InitWindow(screenWidth, screenHeight, "Final");
    
    // Font consola = LoadFontEx("resources/font/consola.ttf", 50, 0, 250);
    // SetTextureFilter(consola.texture, TEXTURE_FILTER_BILINEAR);
    
    // Image meursault = LoadImage("meursault.png");
    // Texture2D meursaultTexture = LoadTextureFromImage(meursault);
    // Image thumbsault = LoadImage("thumbsault.png");
    // Texture2D thumbsaultTexture = LoadTextureFromImage(thumbsault);
    // Image steamsault = LoadImage("steamsault.png");
    // Texture2D steamsaultTexture = LoadTextureFromImage(steamsault);

    Image t1 = LoadImage("Tiles/dirt.png");
    Image t2 = LoadImage("Tiles/grass_block_side.png");
    Image t3 = LoadImage("Tiles/grass_block_top.png");
    Texture2D t_t1 = LoadTextureFromImage(t1);
    Texture2D t_t2 = LoadTextureFromImage(t2);
    Texture2D t_t3 = LoadTextureFromImage(t3);

    // UnloadImage(meursault);
    // UnloadImage(thumbsault);
    // UnloadImage(steamsault);
    UnloadImage(t1);
    UnloadImage(t2);
    UnloadImage(t3);

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // reveal one cell at a time in row-major order
        if (IsKeyPressed(KEY_SPACE) && nextCellIndex < totalCells) {
            int r = nextCellIndex / cols;
            int c = nextCellIndex % cols;
            revealedMap[r][c] = worldMap[r][c];
            nextCellIndex++;
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);

            float cellW = (float)screenWidth / (float)cols;
            float cellH = CH;

            // float drawW = cellH * 1.0f;
            // float drawH = cellH * 1.0f;

            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < cols; j++) {
                    char tile = worldMap.at(i).at(j);
                    float centerX = cellH * (j + 1) - cellH * 0.5f;
                    float centerY = cellH * (i + 1) - cellH * 0.5f;

                    // if (tile == '?') {
                    //     // unexplored cell placeholder
                    //     DrawRectangle(
                    //         (int)(j * cellW),
                    //         (int)(i * cellH),
                    //         (int)cellW,
                    //         (int)cellH,
                    //         DARKGRAY
                    //     );
                    //     DrawRectangleLines(
                    //         (int)(j * cellW),
                    //         (int)(i * cellH),
                    //         (int)cellW,
                    //         (int)cellH,
                    //         BLACK
                    //     );
                    //     DrawText("?", (int)(centerX - 8), (int)(centerY - 14), 28, RAYWHITE);
                    //if (0 == 0) {
                        Texture2D tex;
                        if (tile == 'X') {
                            tex = t_t1;
                        } else if (tile == 'C') {
                            tex = t_t2;
                        } else if (tile == 'D') {
                            tex = t_t3;
                        }

                        Rectangle source = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };
                        Rectangle location = { centerX, centerY, (float)cellH, (float)cellH };
                        Vector2 origin = { (float)cellH * 0.5f, (float)cellH * 0.5f };

                        DrawTexturePro(tex, source, location, origin, 0.0f, WHITE);
                    //}
                
                }
            }

            // HUD indicator showing reveal progress
            DrawText(
                TextFormat("Revealed: %d / %d (Press SPACE)", nextCellIndex, totalCells),
                16,
                16,
                24,
                YELLOW
            );

        EndDrawing();
        }
    
    // UnloadTexture(meursaultTexture);
    // UnloadTexture(thumbsaultTexture);
    // UnloadTexture(steamsaultTexture);
    UnloadTexture(t_t1);
    UnloadTexture(t_t2);
    UnloadTexture(t_t3);

    CloseWindow();

    return 0;
    }





//=============================================================================================================
//=============================================================================================================
//=============================================================================================================
//=============================================================================================================
//=============================================================================================================
//=============================================================================================================
//=============================================================================================================
//=============================================================================================================
//=============================================================================================================
//=============================================================================================================








// #include <iostream>
// #include "raylib.h"
// #include "functions.cpp"
// using namespace std;

// // Looking at: https://www.raylib.com/examples/text/loader.html?name=text_input_box

// #define MAX_INPUT_CHARS     9

// int main() {

//     cout << "Hello world!\n";

//     const int screenWidth = 1440;
//     const int screenHeight = 1080;
    
//     vector<string> bookASCII = getAscii("resources/text/book.txt");

//     for (string line : bookASCII) {
//         cout << line << endl;
//     }

//     InitWindow(screenWidth, screenHeight, "Entering Text");
//     SetTargetFPS(60);
    
//     //LoadFontEx loads the font, default font size, and range of characters from 0 to 250
//     Font consola = LoadFontEx("resources/font/consola.ttf", 50, 0, 250);
//     SetTextureFilter(consola.texture, TEXTURE_FILTER_BILINEAR);

//     char inputText[MAX_INPUT_CHARS + 1] = "\0"; // we factor in an extra space for null terminator
//     int letterCount = 0;

//     Rectangle textBox = {screenWidth * .5 - ((screenWidth * .25)/2), screenHeight * .25 - ((screenHeight * .1)/2), screenWidth * .25, screenHeight * .1};
//     bool mouseOnText = false;

//     int framesCounter = 0;

//     bool shouldExit = false; 

//     while (!WindowShouldClose() && !shouldExit) {

//         if (CheckCollisionPointRec(GetMousePosition(), textBox)) {
//             mouseOnText = true;
//         } else {
//             mouseOnText = false;
//         }

//         if (mouseOnText) {
//             SetMouseCursor(MOUSE_CURSOR_IBEAM);
//             int key = GetCharPressed(); // getting our key input
//             while (key > 0) { // check if more characters have been pressed in the same frame
//                 if ((key >= 32) && (key <= 125) && (letterCount < MAX_INPUT_CHARS)) { // check if its specifically the keys we want to look at, and below our limit
//                     inputText[letterCount] = (char) key;
//                     inputText[letterCount+1] = '\0'; // null terminator
//                     letterCount++;
//                 }
//                 key = GetCharPressed();
//             }
//             if (IsKeyPressed(KEY_BACKSPACE)) {
//                 letterCount--;
//                 if (letterCount < 0) {
//                     letterCount = 0;
//                 }
//                 inputText[letterCount] = '\0';
//             }
//             if (IsKeyPressed(KEY_ESCAPE)) {
//                 shouldExit = true;
//             }
//         } else {
//             SetMouseCursor(MOUSE_CURSOR_DEFAULT);
//         }

//         if (mouseOnText) {
//             framesCounter++;
//         } else {
//             framesCounter = 0;
//         }

//         BeginDrawing();
//             ClearBackground(RAYWHITE);
//             DrawText("PLACE MOUSE OVER INPUT BOX!", screenWidth * .5 - (MeasureText("PLACE MOUSE OVER INPUT BOX!", 20)/2), screenHeight * .2 - 20, 20, GRAY);
//             DrawRectangleRec(textBox, LIGHTGRAY);
            
//             //============ascii
//             for (int i = 0; i < bookASCII.size(); i++) {
//                 // MeasureTextEx returns a vector (x,y) of size of font
//                 DrawTextEx(consola, bookASCII.at(i).c_str(), {static_cast<float>(screenWidth/2.0f) - MeasureTextEx(consola, "   /         /,", 50, 0).x/2, static_cast<float>(screenHeight * .35f + (i * 58))}, 50.0f, 0.0f, BLACK);
//             }


//             //=====
//             if (mouseOnText) {
//                 DrawRectangleLines((int) textBox.x, (int) textBox.y, (int) textBox.width, (int) textBox.height, BLACK);
//             } else {
//                 DrawRectangleLines((int) textBox.x, (int) textBox.y, (int) textBox.width, (int) textBox.height, BLACK);
//             }
//             DrawText(inputText, (int) textBox.x+9, (int) textBox.y+28, 64, BLACK);

//             DrawText(TextFormat("INPUT CHARS: %i/%i", letterCount, MAX_INPUT_CHARS), screenWidth * .5 - MeasureText("INPUT CHARS: 0/9", 20)/2, screenHeight * .3, 20, DARKGRAY);

//             if (mouseOnText) {
//                 if (letterCount < MAX_INPUT_CHARS) {
//                     if (((framesCounter/20)%2) == 0) {
//                         DrawText("_", (int) textBox.x + 8 + MeasureText(inputText, 72), (int) textBox.y + 45, 72, BLACK);
//                     }
//                 }
//             }


//         EndDrawing();
//     }

//     CloseWindow();

//     cout << inputText;

//     return 0;
// }

// // not in use
// bool IsAnyKeyPressed() {
//     bool keyPressed = false;
//     int key = GetKeyPressed();
//     if ((key >= 32) && (key <= 126)) {
//         keyPressed = true;
//     }
//     return keyPressed;
// }




//  cmake -B build -G "MinGW Makefiles" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
//  cmake --build build
//  .\build\main.exe