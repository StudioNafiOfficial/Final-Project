#include "raylib.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream> // helps split a paragraph into individual words
#include <algorithm> // we'll need this for max and clamp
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

int main() {
    InitWindow(800, 600, "Final");
    SetTargetFPS(60);

    Terminal terminal({10, 10, 520, 580});

    // game state variables
    bool hasKey = false;
    bool doorOpen = false;

    // open story text using diff colors
    terminal.Print("=== THE DARK FOREST ===", GOLD);
    terminal.Print("");
    terminal.Print("You wake up on the cold, damp floor of a dark forest. Twisted trees block out the moonlight, and an iron gate stands to the north.");
    terminal.Print("Type 'help' for commands.", SKYBLUE);
    
    while (!WindowShouldClose()) {

        // Grab the command if the player pressed Enter this frame
        string cmd = terminal.Update();

        if (!cmd.empty()) {
            if (cmd == "help") {
                terminal.Print("Commands: look, search, take key, open gate", SKYBLUE);
            }
            else if (cmd == "look") {
                terminal.Print("Twisted trees surround you. There is a pile of leaves nearby and a locked iron gate to the north.");
            }
            else if (cmd == "search") {
                if (!hasKey) {
                    terminal.Print("You kick aside the leaves and spot a rusty key!", YELLOW);
                } else {
                    terminal.Print("There is nothing else in the leaves.");
                }
            }
            else if (cmd == "take key") {
                if (!hasKey) {
                    hasKey = true;
                    terminal.Print("You picked up the rusty key.", GREEN);
                } else {
                    terminal.Print("You already have the key.");
                }
            }
            else if (cmd == "open gate") {
                if (doorOpen) {
                    terminal.Print("The gate is already wide open.");
                } else if (hasKey) {
                    doorOpen = true;
                    terminal.Print("The rusty key turns with a loud click. The iron gate swings open!", GOLD);
                } else {
                    terminal.Print("The gate is locked tight. You need a key.", RED);
                }
            }
            else {
                terminal.Print("I don't understand '" + cmd + "'.", GRAY);
            }
        }


        terminal.Update();
        BeginDrawing();
            ClearBackground(BLACK);
            terminal.Draw();
        EndDrawing();

    }

    CloseWindow();
    return 0;

}