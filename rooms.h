#pragma once // prevents duplicate include errors

#include <string>
#include <unordered_map>
#include <vector>
using namespace std;


class Room {

    private:
        string id;
        string title;
        string description;
        unordered_map<string, string> exits; // direction -> target room ID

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
        bool HasSearchedLeaves() const;
        void SetSearchedLeaves(bool searched);

        bool IsGateOpen() const;
        void SetGateOpen(bool open);

};

struct GameState {
    string currentRoomId;
    bool hasKey = false;
};

unordered_map<string, Room> CreateRooms();