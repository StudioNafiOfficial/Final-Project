#include "raylib.h"
#include "bandit.h"
#include "rooms.h"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <sstream> // helps split a paragraph into individual words
#include <algorithm> // we'll need this for max and clamp
#include <cstdlib> // for srand, rand
#include <ctime> // for time
using namespace std;

// holds both a line of text and its color
struct LogLine {
    string text;
    Color color;
};

struct Terminal {
    Rectangle bounds;
    string currentInput;
    vector<LogLine> history; // list of saved lines
    int scrollOffset = 0; // how many lines we've scrolled up

    int fontSize = 20;
    int lineHeight = 26; // space between each line (font size + small gap)
    int padding = 15;

    Terminal(Rectangle rect) {
        bounds = rect;
    }

    // auto wraps text
    void Print(const string& text, Color color = LIGHTGRAY) {
        if (text.empty()) {
            history.push_back({ "", color});
            scrollOffset = 0;
            return; // stops lines from being pushed twice
        }

        int maxWidth = static_cast<int>(bounds.width) - (padding * 2);
        istringstream stream(text);
        string word;
        string currentLine;
        
        while (stream >> word) {
            string testLine;
            // test what the line would look like if we added this word
            if (currentLine.empty()) {
                testLine = word;
            } else {
                testLine = currentLine + " " + word;
            }

            // measure how many pixels wide that test line is
            if (MeasureText(testLine.c_str(), fontSize) > maxWidth && (!currentLine.empty())) {
                // too wide, save the current lien and start a new one with teh word
                history.push_back({currentLine, color});
                currentLine = word;
            } else {
                currentLine = testLine;
            }
        }

        // save whatever leftover words are on teh final line
        if (!currentLine.empty()) {
            history.push_back({currentLine, color});
        }

        scrollOffset = 0;

    }

    // returns the command the player entered (or "" if they havent pressed it)
    string Update() {

        string submittedCommand = "";

        // check if user typed a character
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 125) { // only want specific keys
                currentInput += static_cast<char>(key);
            }
            key = GetCharPressed();
        }

        // delete last character is backspace is pressed
        if (IsKeyPressed(KEY_BACKSPACE) && !currentInput.empty()) {
            currentInput.pop_back();
        }

        // saved the typed text to history and celar the prompt when enter is pressed
        if (IsKeyPressed(KEY_ENTER) && !currentInput.empty()) {
            submittedCommand = currentInput;
            Print("> " + currentInput, GREEN);
            currentInput.clear();
        }

        // mouse wheel scrolling when hovering over the terminal
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f && CheckCollisionPointRec(GetMousePosition(), bounds)) {
            scrollOffset += static_cast<int>(wheel);
            int maxScroll = max(0, static_cast<int>(history.size()) - 1); 
            scrollOffset = clamp(scrollOffset, 0, maxScroll);
        }

        return submittedCommand;

    }

    void Draw() const {
        // draw the dark background box and border
        DrawRectangleRec(bounds, {20, 20, 25, 255});
        DrawRectangleLinesEx(bounds, 2.0f, GREEN);

        // calculate how many lines can fit inside the box at once
        int visibleLines = static_cast<int>((bounds.height - padding * 2) / lineHeight);
        // total lines = all saved history lines + 1 (active prompt)
        int totalLines = static_cast<int>(history.size()) + 1;

        /** 
            figure out which line index to start drawing from
            if totalLines <= visibleLines, startIndex is 0 (draws top-to-bottom)
            once the box fills up, startIndex shifts down so the bottom stays visible
        */
        int startIndex = max(0, totalLines - visibleLines - scrollOffset);

        // lock drawing inside terminal window (rectangle)
        BeginScissorMode( // weird name
            static_cast<int>(bounds.x) + 2,
            static_cast<int>(bounds.y) + 2,
            static_cast<int>(bounds.width) - 4,
            static_cast<int>(bounds.height) - 4
        );

        int currentY = static_cast<int>(bounds.y) + padding; // start near the top of the box

        // loop through every saved line and draw it moving downard starting from startIndex
        for (size_t i = startIndex; i < static_cast<int>(history.size()); i++) { // I caved :( i dont like using size_t cause it looks silly to me but im tired of the warning
            DrawText(history[i].text.c_str(), static_cast<int>(bounds.x) + padding, currentY, fontSize, history[i].color);
            currentY += lineHeight;
        }

        // draw what the user is typing right below the last history line
        string prompt = "> " + currentInput + "_";
        DrawText(prompt.c_str(), bounds.x + 15, currentY, fontSize, GREEN);

        EndScissorMode();
    }
};

static void PrintRoom(Terminal& terminal, const Room& room);
static Color BiomeFill(char code, bool visited);
static void DrawSidebarMap(
    const vector<vector<char>>& grid,
    const unordered_map<string, Room>& rooms,
    const GameState& state,
    Rectangle sidebar
);

static void DrawCreditsCorner(Rectangle sidebar, const string& playerName, const string& partnerName);

bool loading = true;
bool mainscr = false;

void loadingScrF(const int& screenWidth, const int& screenHeight, vector<vector<string>>& bookASCII, vector<int>& bookWidths, const float fontSize, Font font, float& frame, int& cframe, int& fade, Color& cColor);
void populateBookASCII(vector<vector<string>>& bookASCII, vector<int>& bookWidths, const float fontSize, Font font);

static void ClearActiveBandit(GameState& state);

int main() {
    InitWindow(800, 600, "Final");

    //========================================= LOADING SCREEN VARIABLES =========================================
    const int screenWidth = 800;
    const int screenHeight = 600;

    Font consola = LoadFontEx("resources/font/consola.ttf", 50, 0, 250);
    SetTextureFilter(consola.texture, TEXTURE_FILTER_BILINEAR);
    const float fontSize = 50.0f;

    vector<vector<string>> bookASCII;
    vector<int> bookWidths(30);

    float frame = 0.0f;
    int cframe = 0;
    int fade = 0;

    Color cColor = { 245, 245, 245, 255};

    //============================================================================================================

    
    srand(static_cast<unsigned int>(time(nullptr)));
    Bandit bandit("Forest Bandit", 30);
    SetTargetFPS(60);

    Terminal terminal({ 10, 10, 520, 580 });
    Rectangle sidebar = { 545, 10, 245, 580 };

    vector<vector<char>> mapGrid = CreateMapGrid();
    unordered_map<string, Room> rooms = CreateRooms();

    GameState state;
    state.currentRoomId = RoomKey(state.row, state.col);
    rooms.at(state.currentRoomId).SetVisited(true);
    //if (!loading) {
        PrintRoom(terminal, rooms.at(state.currentRoomId));
        terminal.Print("Type 'help' for commands.", SKYBLUE);
    //}

    while (!WindowShouldClose()) {
        if (loading && !mainscr) {
            //nothing here
        } else if (!loading && mainscr) {
                //(MAIN CODE)
            string cmd = terminal.Update();

            if (!cmd.empty()) {

                if (cmd == "restart") {
                    ClearActiveBandit(state);
                    state = GameState{};
                    rooms = CreateRooms();
                    state.currentRoomId = RoomKey(state.row, state.col);
                    rooms.at(state.currentRoomId).SetVisited(true);
                    terminal.history.clear();
                    PrintRoom(terminal, rooms.at(state.currentRoomId));
                    terminal.Print("Type 'help' for commands.", SKYBLUE);
                }

                else if (state.gameOver) {
                    terminal.Print("You were defeated. Type 'restart' to try again.", RED);
                } 
                
                else if (state.escaped) {
                    terminal.Print("You already escaped! Type 'restart' to play again.", GOLD);
                }

                else if (state.inCombat) {
                    if (cmd == "fight") {
                        state.inCombat = false;
                        if (state.activeBandit->ResolveFight()) {
                            terminal.Print("You beat the " + state.activeBandit->GetName() + " and claim the area!", GREEN);
                            ClearActiveBandit(state);
                        } else {
                            ClearActiveBandit(state);
                            state.gameOver = true;
                            terminal.Print("The bandit struck you down. YOU LOSE! Type 'restart' to try again.", RED);
                        }
                    }
                    else if (cmd == "flee") {
                        if (state.activeBandit->TryFlee()) {
                            state.inCombat = false;
                            state.row = state.prevRow;
                            state.col = state.prevCol;
                            state.currentRoomId = state.prevRoomID;
                            terminal.Print("You scramble back to safety!", SKYBLUE);
                            PrintRoom(terminal, rooms.at(state.currentRoomId));
                            ClearActiveBandit(state);
                        } else {
                            ClearActiveBandit(state);
                            state.inCombat = false;
                            state.gameOver = true;
                            terminal.Print("You tripped while running! The bandit caught you. YOU LOSE! Type 'restart' to try again.", RED);
                        }
                    }
                }
                
                else {

                    /**
                     * NOTE: AI USAGE WAS USED IN THIS PART OF THE CODE.
                     * This part of the code involves dialogue branching and movement logic, 
                     * which was proven to be more challenging than expected. A lot of
                     * time was spent just trying to fix up errors that occured here.
                     * As I result, I ended up telling Gemini
                     * "heres my script, write the branching if-statements"
                     * high-level instructions on what each branch should do were given in the script.
                     */

                    Room& current = rooms.at(state.currentRoomId);

                    string direction;
                    if (cmd.rfind("go ", 0) == 0) {
                        direction = cmd.substr(3);
                    } else if (cmd == "north" || cmd == "south" || cmd == "east" || cmd == "west") {
                        direction = cmd;
                    }

                    if (!direction.empty()) {
                        if (!current.HasExit(direction)) {
                            terminal.Print("You can't go " + direction + " from here.", GRAY);
                        } else {
                            int nextRow = state.row;
                            int nextCol = state.col;
                            if (direction == "north") nextRow--;
                            else if (direction == "south") nextRow++;
                            else if (direction == "west") nextCol--;
                            else if (direction == "east") nextCol++;

                            string nextId = RoomKey(nextRow, nextCol);
                            Room& nextRoom = rooms.at(nextId);

                            if (mapGrid[nextRow][nextCol] == 'G' && !nextRoom.IsGateOpen()) {
                                terminal.Print("The iron gate blocks that tile. Try 'open gate'.", RED);
                            } else {
                                state.prevRow = state.row;
                                state.prevCol = state.col;
                                state.prevRoomID = state.currentRoomId;

                                state.row = nextRow;
                                state.col = nextCol;
                                state.currentRoomId = nextId;
                                nextRoom.SetVisited(true);
                                PrintRoom(terminal, nextRoom);

                                if (mapGrid[nextRow][nextCol] == 'G' && !state.escaped) {
                                    state.escaped = true;
                                    terminal.Print("You slip past the open iron gate onto the road to safety. YOU WIN!", GOLD);
                                }
                                else if (!state.escaped && bandit.ShouldAppear() && state.activeBandit == nullptr) {
                                    state.activeBandit = new Bandit(bandit);
                                    state.inCombat = true;
                                    terminal.Print("A " + bandit.GetName() + " leaps from the shadows!", RED);
                                    terminal.Print("Type 'fight' (50/50) or 'flee' (65% to retreat).", YELLOW);
                                }

                            }
                        }
                    }

                    else if (cmd == "help") {
                        terminal.Print("Commands: look, go <dir> (or north/south/east/west), search, take key, open gate", SKYBLUE);
                    }

                    else if (cmd == "look") {
                        PrintRoom(terminal, current);
                    }

                    else if (cmd == "search") {
                        if (mapGrid[state.row][state.col] == 'M' && !state.hasKey) {
                            current.SetSearchedLeaves(true);
                            terminal.Print("You kick aside the leaves and spot a rusty key!", YELLOW);
                        } else {
                            terminal.Print("You don't find anything new here.");
                        }
                    }

                    else if (cmd == "take key") {
                        if (mapGrid[state.row][state.col] == 'M' && current.HasSearchedLeaves() && !state.hasKey) {
                            state.hasKey = true;
                            terminal.Print("You picked up the rusty key.", GREEN);
                        } else if (state.hasKey) {
                            terminal.Print("You already have the key.");
                        } else {
                            terminal.Print("There is no key in plain sight here.");
                        }
                    }
                    
                    else if (cmd == "open gate") {
                        // check if you're on a neighboring tile
                        struct Neighbor { const char* dir; int dr; int dc; };
                        const Neighbor dirs[4] = {
                            { "north", -1,  0 },
                            { "south",  1,  0 },
                            { "west",   0, -1 },
                            { "east",   0,  1 }
                        };

                        int gateRow = -1;
                        int gateCol = -1;
                        string gateDir;

                        for (const auto& d : dirs) {
                            int r = state.row + d.dr;
                            int c = state.col + d.dc;
                            if (r >= 0 && r < kGridSize && c >= 0 && c < kGridSize && mapGrid[r][c] == 'G') {
                                gateRow = r;
                                gateCol = c;
                                gateDir = d.dir;
                                break;
                            }
                        }

                        if (gateRow == -1) {
                            terminal.Print("There is no gate adjacent to you.", GRAY);
                        } else {
                            Room& gateRoom = rooms.at(RoomKey(gateRow, gateCol));
                            if (gateRoom.IsGateOpen()) {
                                terminal.Print("The gate to the " + gateDir + " is already wide open.");
                            } else if (state.hasKey) {
                                gateRoom.SetGateOpen(true);
                                gateRoom.SetVisited(true); // reveals 'G' on the map once unlocked
                                terminal.Print("The rusty key turns. The iron gate to the " + gateDir + " swings open!", GOLD);
                            } else {
                                terminal.Print("The gate to the " + gateDir + " is locked. Find a key in a camp ('M').", RED);
                            }
                        }
                    }
                    
                    else {
                        terminal.Print("I don't understand '" + cmd + "'.", GRAY);
                    }

                }
            }
        } else {
            cout << "\n\n\nERROR\n\n\n";
        }

        BeginDrawing();
            ClearBackground(BLACK);
                if (loading && !mainscr) {
                    loadingScrF(screenWidth, screenHeight, bookASCII, bookWidths, fontSize, consola, frame, cframe, fade, cColor);
                } else if (!loading && mainscr) {
                    //to do (MAIN CODE)
                    ClearBackground(BLACK);
                    terminal.Draw();
                    DrawSidebarMap(mapGrid, rooms, state, sidebar);
                    BeginDrawing();
                    DrawCreditsCorner(sidebar, "Nafi", "Nick");
                } else {
                    cout << "\n\n\nERROR\n\n\n";
                }

        EndDrawing();

        // BeginDrawing();
        //     ClearBackground(BLACK);
        //     terminal.Draw();
        //     DrawSidebarMap(mapGrid, rooms, state, sidebar);
        //     BeginDrawing();
        //     DrawCreditsCorner(sidebar, "Nafi", "Nick");
        // EndDrawing();
    }

    CloseWindow();
    ClearActiveBandit(state);
    return 0;
}


//================================================================================================
//================================================================================================
//================================================================================================
//================================================================================================

void loadingScrF(const int& screenWidth, const int& screenHeight, vector<vector<string>>& bookASCII, vector<int>& bookWidths, const float fontSize, Font font, float& frame, int& cframe, int& fade, Color& cColor) {
    //ascii animation
    //--------------------------> Nafi found the original ascii book, (frame 1 / file book1.txt), i typed out the other 29 frames to open the book
    float dt = GetFrameTime();
    
    //Color cColor = { 245, 245, 245, 255};
    //used google ai here a little because for some reason I thought I could just for loop and usleep to animate the ascii, instead i just had to use dt and add it to a variable and preform simple checks
    if (bookASCII.size() < 30) {
        populateBookASCII(bookASCII, bookWidths, fontSize, font);
    }
    //fade = 0;
    frame += dt;          //if cframe < 30, when cframe = 29, it will iterate one more time and push it to 30 which does not exist
    if ((frame > 1.0f) && (cframe < 29)) {
        cframe++;
        frame = 0.0f;
    } else if (((frame > 0.07f) && (cframe != 0)) && (cframe < 29)) {
        cframe++;
        frame = 0.0f;
    } else if ((frame > 1.0f) && (cframe == 29) && (fade == 0)){
        cout << "Finished Loading!" << endl;
        fade = 1;
        frame = 0.0f;
        cout << "\nFading..\n\n";

    } else if ((frame > (1.0f/60.0f)) && (cColor.a > 0) && (cframe == 29) && (fade > 0) && (fade < 124)) {
        if ((cColor.r - 2 > 0)) {
            cColor.r = cColor.r - 2;
            cColor.g = cColor.g - 2;
            cColor.b = cColor.b - 2;
        }
        //cColor.a = cColor.a - 1;
        fade++;
        frame = 0.0f;
        
    } else if ((frame > 1.0f) && (cframe == 29) && (fade >= 124)) {
        cColor.r = 0;
        cColor.g = 0;
        cColor.b = 0;
        frame = 0.0f;
        loading = false;
        mainscr = true;
        //cout << "\n\n\n\n\n\n\ngot here\n\n\n\n\n\n\n\n";
    }

    //for (unsigned int i = 0; i < bookASCII.size(); i++) {
    for (unsigned int j = 0; j < bookASCII.at(cframe).size(); j++) { //- (bookWidths.at(0)/2.0f)
        DrawTextEx(font, bookASCII.at(cframe).at(j).c_str(), {(float)(screenWidth/2.0f - (bookWidths.at(cframe)/2.0f)) , (float)(screenHeight * 0.05f + (j * 58))}, 50.0f, 0.0f, cColor);
    }
    //}
}

vector<string> getAscii(string filePath) {
    vector<string> asciiText;
    string line;
    ifstream ascii;
    ascii.open(filePath);

    if (ascii.is_open()) {
        while (getline(ascii, line)) {
            asciiText.push_back(line);
        }
        ascii.close();
    } else {
        asciiText.push_back("couldn't find file");
    }

    return asciiText;
}

int asciiSize(vector<string> file, float fontSize, Font font) {
    int max = 0;
    for (string line : file) {
        int c = MeasureTextEx(font, line.c_str(), fontSize, 0.0f).x;
        if (c > max){
            max = c;
        }
    }
    return max;
}

void populateBookASCII(vector<vector<string>>& bookASCII, vector<int>& bookWidths, const float fontSize, Font font) {
    for (int i = 1; i <= 30; i++) {
        string temp1 = "resources/text/BookAscii/book";
        temp1 += to_string(i);
        temp1 += ".txt";
        vector<string> bookTemp = getAscii(temp1);
        //cout << temp1 << endl;
        bookASCII.push_back(bookTemp);
        bookWidths.at(i - 1) = asciiSize(bookTemp, fontSize, font);
    }
}

//================================================================================================
//================================================================================================
//================================================================================================
//================================================================================================


static void PrintRoom(Terminal& terminal, const Room& room) {
    terminal.Print("=== " + room.GetTitle() + " ===", GOLD);
    terminal.Print("");
    terminal.Print(room.GetDescription());
    terminal.Print("Exits: " + room.ExitListString(), SKYBLUE);
}

static Color BiomeFill(char code, bool visited) {
    if (!visited) {
        return {28, 28, 35, 255};
    }

    switch (code) { // smarter/more readable branching than if statements
        case 'G': return {85, 45, 45, 255};
        case 'R': return {60, 58, 72, 255};
        case 'S': return {42, 68, 85, 255};
        case 'M': return {72, 66, 38, 255};
        default:  return {36, 62, 44, 255}; // 'F' forest
    }

}

/**
 * NOTE: Map ideas were stolen from previous projects of mine that used pygame instead of raylib.
 * All I did was rewrite everything in the way c++ and raylib do things.
 */
static void DrawSidebarMap(
    const vector<vector<char>>& grid,
    const unordered_map<string, Room>& rooms,
    const GameState& state,
    Rectangle sidebar
)   {
   
    // Sidebar panel
    DrawRectangleRec(sidebar, {20, 20, 25, 255});
    DrawRectangleLinesEx(sidebar, 2.0f, LIGHTGRAY);

    // map header
    const char* title = "MAP";
    int titleSize = 24;
    int titleW = MeasureText(title, titleSize);
    int titleX = static_cast<int>(sidebar.x) + (static_cast<int>(sidebar.width) - titleW) / 2;
    int titleY = static_cast<int>(sidebar.y) + 14;
    DrawText(title, titleX, titleY, titleSize, RAYWHITE);

    // 5x5 grid sized to fit nicely
    int cellSize = 38;
    int gap = 5;
    int gridWidth = kGridSize * cellSize + (kGridSize - 1) * gap;
    int startX = static_cast<int>(sidebar.x) + (static_cast<int>(sidebar.width) - gridWidth) / 2;
    int startY = titleY + 38;
    
    for (int r = 0; r < kGridSize; ++r) {
        for (int c = 0; c < kGridSize; ++c) {
            Rectangle cell = {
                static_cast<float>(startX + c * (cellSize + gap)),
                static_cast<float>(startY + r * (cellSize + gap)),
                static_cast<float>(cellSize),
                static_cast<float>(cellSize)
            };

            const Room& room = rooms.at(RoomKey(r, c));
            bool visited = room.IsVisited();
            bool isCurrent = (r == state.row && c == state.col);

            DrawRectangleRec(cell, BiomeFill(grid[r][c], visited));
            DrawRectangleLinesEx(cell, isCurrent ? 3.0f : 1.5f, isCurrent ? GOLD : RAYWHITE); // ternary operator is more readable

            char symbol = visited ? grid[r][c] : '?';
            string label(1, symbol);
            int labelSize = 20;
            int textW = MeasureText(label.c_str(), labelSize);

            DrawText(
                label.c_str(),
                static_cast<int>(cell.x) + (cellSize - textW) / 2,
                static_cast<int>(cell.y) + (cellSize - labelSize) / 2,
                labelSize,
                isCurrent ? GOLD : (visited ? RAYWHITE : GRAY)
            );
        }
    }

    // divider line
    int dividerY = startY + kGridSize * cellSize + (kGridSize - 1) * gap + 18;
    DrawLine(
        static_cast<int>(sidebar.x) + 2,
        dividerY,
        static_cast<int>(sidebar.x + sidebar.width) - 2,
        dividerY,
        LIGHTGRAY
    );

    // legend
    int legendY = dividerY + 14;
    DrawText("? = Unexplored", static_cast<int>(sidebar.x) + 14, legendY, 16, GRAY);
    DrawText("Gold = You", static_cast<int>(sidebar.x) + 14, legendY + 22, 16, GOLD);
    DrawText("F Forest  M Camp", static_cast<int>(sidebar.x) + 14, legendY + 50, 15, LIGHTGRAY);
    DrawText("S Shrine  R Ruins", static_cast<int>(sidebar.x) + 14, legendY + 70, 15, LIGHTGRAY);
    DrawText("G Gate", static_cast<int>(sidebar.x) + 14, legendY + 90, 15, LIGHTGRAY);
}

static void DrawCreditsCorner(Rectangle sidebar, const string& playerName, const string& partnerName) {
    int fontSize = 15;
    int padding = 14;
    int lineGap = 18;

    int baseY = static_cast<int>(sidebar.y + sidebar.height) - padding - (lineGap * 2);
    int x = static_cast<int>(sidebar.x) + padding;

    DrawLine(x, baseY - 10, static_cast<int>(sidebar.x + sidebar.width) - padding, baseY - 10, DARKGRAY);
    DrawText("Made by:", x, baseY, fontSize, GRAY);
    DrawText((playerName + " & " + partnerName).c_str(), x, baseY + lineGap, fontSize, LIGHTGRAY);
}

static void ClearActiveBandit(GameState& state) {
    delete state.activeBandit;
    state.activeBandit = nullptr;
    state.inCombat = false;
}
