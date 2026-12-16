// #include <iostream>
// #include "raylib.h"
// #include <vector>
// using namespace std;

// int main() {
//     const int CH = 125;
//     const int CW = 125;
//     cout << "Hello world!\n";

//     // true map layout
//     vector<vector<char>> worldMap = {
//         {'C', 'C', 'C', 'C', 'C'},
//         {'X', 'X', 'X', 'X', 'X'},
//         {'X', 'X', 'X', 'X', 'X'},
//         {'X', 'X', 'X', 'X', 'X'},
//         {'D', 'D', 'X', 'X', 'D'}
//     };

//     // unexplored map starts with '?' in every cell
//     vector<vector<char>> revealedMap(
//         worldMap.size(),
//         vector<char>(worldMap[0].size(), '?')
//     );

//     int rows = (int)worldMap.size();
//     int cols = (int)worldMap[0].size();
//     int totalCells = rows * cols;
//     int nextCellIndex = 0; // tracks which cell to reveal next on SPACE

//     int screenWidth = 1440;
//     int screenHeight = 1080;

//     InitWindow(screenWidth, screenHeight, "Final");
    
//     // Font consola = LoadFontEx("resources/font/consola.ttf", 50, 0, 250);
//     // SetTextureFilter(consola.texture, TEXTURE_FILTER_BILINEAR);
    
//     // Image meursault = LoadImage("meursault.png");
//     // Texture2D meursaultTexture = LoadTextureFromImage(meursault);
//     // Image thumbsault = LoadImage("thumbsault.png");
//     // Texture2D thumbsaultTexture = LoadTextureFromImage(thumbsault);
//     // Image steamsault = LoadImage("steamsault.png");
//     // Texture2D steamsaultTexture = LoadTextureFromImage(steamsault);

//     Image t1 = LoadImage("Tiles/dirt.png");
//     Image t2 = LoadImage("Tiles/grass_block_side.png");
//     Image t3 = LoadImage("Tiles/grass_block_top.png");
//     Texture2D t_t1 = LoadTextureFromImage(t1);
//     Texture2D t_t2 = LoadTextureFromImage(t2);
//     Texture2D t_t3 = LoadTextureFromImage(t3);

//     // UnloadImage(meursault);
//     // UnloadImage(thumbsault);
//     // UnloadImage(steamsault);
//     UnloadImage(t1);
//     UnloadImage(t2);
//     UnloadImage(t3);

//     SetTargetFPS(60);

//     while (!WindowShouldClose()) {
//         // reveal one cell at a time in row-major order
//         if (IsKeyPressed(KEY_SPACE) && nextCellIndex < totalCells) {
//             int r = nextCellIndex / cols;
//             int c = nextCellIndex % cols;
//             revealedMap[r][c] = worldMap[r][c];
//             nextCellIndex++;
//         }

//         BeginDrawing();
//             ClearBackground(RAYWHITE);

//             float cellW = (float)screenWidth / (float)cols;
//             float cellH = CH;

//             // float drawW = cellH * 1.0f;
//             // float drawH = cellH * 1.0f;

//             for (int i = 0; i < rows; i++) {
//                 for (int j = 0; j < cols; j++) {
//                     char tile = worldMap.at(i).at(j);
//                     float centerX = cellH * (j + 1) - cellH * 0.5f;
//                     float centerY = cellH * (i + 1) - cellH * 0.5f;

//                     // if (tile == '?') {
//                     //     // unexplored cell placeholder
//                     //     DrawRectangle(
//                     //         (int)(j * cellW),
//                     //         (int)(i * cellH),
//                     //         (int)cellW,
//                     //         (int)cellH,
//                     //         DARKGRAY
//                     //     );
//                     //     DrawRectangleLines(
//                     //         (int)(j * cellW),
//                     //         (int)(i * cellH),
//                     //         (int)cellW,
//                     //         (int)cellH,
//                     //         BLACK
//                     //     );
//                     //     DrawText("?", (int)(centerX - 8), (int)(centerY - 14), 28, RAYWHITE);
//                     //if (0 == 0) {
//                         Texture2D tex;
//                         if (tile == 'X') {
//                             tex = t_t1;
//                         } else if (tile == 'C') {
//                             tex = t_t2;
//                         } else if (tile == 'D') {
//                             tex = t_t3;
//                         }

//                         Rectangle source = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };
//                         Rectangle location = { centerX, centerY, (float)cellH, (float)cellH };
//                         Vector2 origin = { (float)cellH * 0.5f, (float)cellH * 0.5f };

//                         DrawTexturePro(tex, source, location, origin, 0.0f, WHITE);
//                     //}
                
//                 }
//             }

//             // HUD indicator showing reveal progress
//             DrawText(
//                 TextFormat("Revealed: %d / %d (Press SPACE)", nextCellIndex, totalCells),
//                 16,
//                 16,
//                 24,
//                 YELLOW
//             );

//         EndDrawing();
//         }
    
//     // UnloadTexture(meursaultTexture);
//     // UnloadTexture(thumbsaultTexture);
//     // UnloadTexture(steamsaultTexture);
//     UnloadTexture(t_t1);
//     UnloadTexture(t_t2);
//     UnloadTexture(t_t3);

//     CloseWindow();

//     return 0;
//     }
