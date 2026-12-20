#include "rooms.h"

using namespace std;

Room::Room(string id, string title, string description) {
    this->id = id;
    this->title = title;
    this->description = description;
}

const string& Room::GetID() const {
    return id;
}

const string& Room::GetTitle() const {
    return title;
}

const string& Room::GetDescription() const {
    return description;
}

void Room::SetExit(const string& direction, const string& targetRoomID) {
    exits[direction] = targetRoomID;
}

bool Room::HasExit(const string& direction) const {
    return exits.find(direction) != exits.end(); // TIL this points past the last element
}

string Room::GetExit(const string& direction) const {
    auto it = exits.find(direction);
    if (it == exits.end()) {
        return "";
    }
    return it->second;
}

string Room::ExitListString() const {
    if (exits.empty()) {
        return "none";
    }

    string result;
    for (const auto& [dir, target] : exits) { // for the exit values within exits
        if (!result.empty()) {
            result += ", ";
        }
        result += dir;
    }

    return result;
}

bool Room::IsVisited() const {
    return visited;
}

void Room::SetVisited(bool visited) {
    this->visited = visited;
}

bool Room::HasSearchedLeaves() const {
    return searchedLeaves;
}

void Room::SetSearchedLeaves(bool searched) {
    this->searchedLeaves = searched;
}

bool Room::IsGateOpen() const {
    return gateOpen;
}

void Room::SetGateOpen(bool open) {
    this->gateOpen = open;
}


string RoomKey(int row, int col) {
    return to_string(row) + "," + to_string(col);
}

vector<vector<char>> CreateMapGrid() {
    /**
     * F = Dense Forest
     * H = Camp / Clearing
     * S = Moonlit Shrine
     * R = Sunken Ruins
     * G = Iron Gate (locked until key is acquired)
     */
    return {
        {
            {'R', 'R', 'G', 'R', 'R'},
            {'F', 'S', 'S', 'S', 'F'},
            {'F', 'F', 'M', 'F', 'F'},
            {'F', 'M', 'F', 'F', 'F'},
            {'F', 'F', 'F', 'F', 'F'}
        }
    };
}

unordered_map<string, Room> CreateRooms() {
    vector<vector<char>> grid = CreateMapGrid();
    unordered_map<string, Room> rooms;

    for (int r = 0; r < kGridSize; ++r) {
        for (int c = 0; c < kGridSize; ++c) {
            char code = grid[r][c];
            string biome;
            string desc;

            switch (code) {
                case 'G':
                    biome = "IRON GATE";
                    desc = "Towering iron bars block the northern exit. A keyhole glints in the rusted lock.";
                    break;
                case 'R':
                    biome = "ANCIENT RUINS";
                    desc = "Broken pillars and mossy flagstones surround you in quiet silence.";
                    break;
                case 'S':
                    biome = "MOONLIT SHRINE";
                    desc = "Carved stones form a ring around a dry basin catching silver light.";
                    break;
                case 'M':
                    biome = "LEAFY CAMP";
                    desc = "A cold fire pit sits beside a thick pile of damp leaves.";
                    break;
                default:
                    biome = "DARK FOREST";
                    desc = "Twisted trunks crowd the path. Shadows shift between the roots.";
                    break;
            }

            if (r == 4 && c == 2) {
                desc = "You wake up on the cold forest floor at the southern edge. Try exploring north or east.";
            }

            string id = RoomKey(r, c);
            Room room(id, biome + " (" + id + ")", desc);

            if (r > 0) room.SetExit("north", RoomKey(r - 1, c));
            if (r < kGridSize - 1) room.SetExit("south", RoomKey(r + 1, c));
            if (c > 0) room.SetExit("west",  RoomKey(r, c - 1));
            if (c < kGridSize - 1) room.SetExit("east",  RoomKey(r, c + 1));

            rooms.emplace(id, move(room));
        }
    }

    return rooms;
}