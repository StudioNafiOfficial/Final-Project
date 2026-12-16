#include <iostream>
#include "raylib.h"
#include "functions.cpp"

using namespace std;

#define MAX_INPUT_CHARS 15

bool inputscr = true;
bool loading = false;
bool mainscr = false;

void inputKeyPress(char inputText[], int& letterCount, Rectangle& textBox, bool& mouseOnText, int& framesCounter);
void inputScrF(const int& screenWidth, const int& screenHeight, char inputText[], int& letterCount, Rectangle& textBox, bool& mouseOnText, int& framesCounter, string& characterName, string& welcome);
void loadingScrF(const int& screenWidth, const int& screenHeight, vector<vector<string>>& bookASCII, vector<int>& bookWidths, const float fontSize, Font font, float& frame, int& cframe);
void mainScrF(string& welcome);


int main() {

    const int screenWidth = 1440;
    const int screenHeight = 1080;
    
    //========================================== Initialization
    InitWindow(screenWidth, screenHeight, "Text Based Adventure Game (Colorized)");
    SetTargetFPS(60);

    Font consola = LoadFontEx("resources/font/consola.ttf", 50, 0, 250);
    SetTextureFilter(consola.texture, TEXTURE_FILTER_BILINEAR);


    //========================================== INPUT SCREEN VARIABLES ==========================================

    char inputText[MAX_INPUT_CHARS + 1] = "\0";
    int letterCount = 0;
    Rectangle textBox = {screenWidth * .5 - ((screenWidth * .357)/2), screenHeight * .25 - ((screenHeight * .1)/2), screenWidth * .357, screenHeight * .1};
    bool mouseOnText = false;
    int framesCounter = 0;

    //========================================= LOADING SCREEN VARIABLES =========================================

    //vector<string> bookFiles = {"book1", "book2", "book3", "book4", "book5", "book6", "book7", "book8", "book9", "book10", "book11", "book12", "book13", "book14", "book15", "book16", "book17", "book18", "book19", "book20", "book21", "book22", "book23", "book24", "book25", "book26", "book27", "book28", "book29", "book30"};
    const float fontSize = 50.0f;

    vector<vector<string>> bookASCII;
    vector<int> bookWidths(30);

    float frame = 0.0f;
    int cframe = 0;

    //========================================== MAIN SCREEN VARIABLES ===========================================

    string characterName = "";
    string welcome = "Welcome, ";


    //================================================== WINDOW ==================================================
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
                    inputScrF(screenWidth, screenHeight, inputText, letterCount, textBox, mouseOnText, framesCounter, characterName, welcome);
                } else if (!inputscr && loading && !mainscr) {
                    loadingScrF(screenWidth, screenHeight, bookASCII, bookWidths, fontSize, consola, frame, cframe);
                } else if (!inputscr && !loading && mainscr) {
                    mainScrF(welcome); //to do
                } else {
                    cout << "\n\n\nERROR\n\n\n";
                }

        EndDrawing();
    }


    return 0;
}





//=============================== FUNCTIONS, TO BE TRANSFERED INTO functions.cpp FILE LATER ===============================




void inputScrF(const int& screenWidth, const int& screenHeight, char inputText[], int& letterCount, Rectangle& textBox, bool& mouseOnText, int& framesCounter, string& characterName, string& welcome) {
    DrawText("Enter Your Character Name", screenWidth * .5 - (MeasureText("Enter Your Character Name", 20)/2), screenHeight * .2 - 20, 20, GRAY);
    DrawRectangleRec(textBox, LIGHTGRAY);

    if (mouseOnText) {
        DrawRectangleLines((int) textBox.x, (int) textBox.y, (int) textBox.width, (int) textBox.height, BLACK);
    } else {
        DrawRectangleLines((int) textBox.x, (int) textBox.y, (int) textBox.width, (int) textBox.height, BLACK);
    }
    DrawText(inputText, (int) textBox.x+9, (int) textBox.y+45, 42, BLACK);

    DrawText(TextFormat("Input Characters: %i/%i", letterCount, MAX_INPUT_CHARS), screenWidth * .5 - MeasureText("Input Characters: 0/15", 20)/2, screenHeight * .3, 20, DARKGRAY);

    if (mouseOnText) {
        if (letterCount < MAX_INPUT_CHARS) {
            if (((framesCounter/20)%2) == 0) {
                DrawText("_", (int) textBox.x + 12 + MeasureText(inputText, 42), (int) textBox.y + 45, 50, BLACK);
            }
        }
    }


    if (IsKeyPressed(KEY_ENTER) && inputText[0] != '\0') {
        for(int i = 0; i < MAX_INPUT_CHARS; i++) {
            if(inputText[i] != '\0') {
                characterName += inputText[i];
            }
        }
        welcome += characterName + "!";

        inputscr = false;
        loading = true;
        mainscr = false;
    }
}

void loadingScrF(const int& screenWidth, const int& screenHeight, vector<vector<string>>& bookASCII, vector<int>& bookWidths, const float fontSize, Font font, float& frame, int& cframe) {
    //ascii animation
    float dt = GetFrameTime();

    if (bookASCII.size() < 30) {
        populateBookASCII(bookASCII, bookWidths, fontSize, font);
    }

    frame += dt;          //if cframe < 30, when cframe = 29, it will iterate one more time and push it to 30 which does not exist
    if ((frame > 1.0f) && (cframe < 29)) {
        cframe++;
        frame = 0.0f;
    } else if (((frame > 0.07f) && (cframe != 0)) && (cframe < 29)) {
        cframe++;
        frame = 0.0f;
    } else if ((frame > 1.0f) && (cframe == 29)){
        cout << "Finished Loading!" << endl;
        frame = 0.0f;
        
        inputscr = false;
        loading = false;
        mainscr = true;
    }

    //for (unsigned int i = 0; i < bookASCII.size(); i++) {
    for (unsigned int j = 0; j < bookASCII.at(cframe).size(); j++) { //- (bookWidths.at(0)/2.0f)
        DrawTextEx(font, bookASCII.at(cframe).at(j).c_str(), {(float)(screenWidth/2.0f - (bookWidths.at(cframe)/2.0f)) , (float)(screenHeight * 0.2f + (j * 58))}, 50.0f, 0.0f, BLACK);
    }
    //}
}


void mainScrF(string& welcome) {
    DrawText(welcome.c_str(), 5, 5, 30, BLACK);
}



//========================================================================================================================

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