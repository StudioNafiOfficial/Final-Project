#pragma once // prevents duplicate include errors

#include "bandit.h"
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

constexpr int kGridSize = 5; // constexpr tells the compiler it can be evaluated at compile time

class Room {

    private:
        string id;
        string title;
        string description;
        unordered_map<string, string> exits; // direction -> target room ID

        bool visited = false;
        bool searchedLeaves = false;
        bool gateOpen = false;
    
    public:
        Room() = default;
        Room(string id, string title, string description);

        // getters
        const string& GetID() const;
        const string& GetTitle() const;
        const string& GetDescription() const;

        // exit management
        void SetExit(const string& direction, const string& targetRoomID);
        bool HasExit(const string& direction) const;
        string GetExit(const string& direction) const;
        string ExitListString() const;

        // room-specific state
        bool IsVisited() const;
        void SetVisited(bool visited);

        bool HasSearchedLeaves() const;
        void SetSearchedLeaves(bool searched);

        bool IsGateOpen() const;
        void SetGateOpen(bool open);

};

struct GameState {
    int row = 4; 
    int col = 2; // starts at 4, 2
    int prevRow = 4;
    int prevCol = 2;
    string currentRoomId;
    string prevRoomID;
    bool hasKey = false;
    bool escaped = false;
    bool gameOver = false;
    bool inCombat = false;
    Bandit* activeBandit = nullptr;
};

string RoomKey(int row, int col);
vector<vector<char>> CreateMapGrid();
unordered_map<string, Room> CreateRooms();