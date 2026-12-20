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

unordered_map<string, Room> CreateRooms() {
    unordered_map<string, Room> rooms;
    Room forest{
        "forest",
        "THE DARK FOREST",
        "You wake up on the cold, damp floor of a dark forest. Twisted trees block out "
        "the moonlight. A pile of leaves sits to the east, and an iron gate stands to the north."
    };
    forest.SetExit("east", "clearing");
    forest.SetExit("north", "gatehouse");

    Room clearing{
        "clearing",
        "LEAFY CLEARING",
        "A small patch of pale moonlight hits a mound of damp leaves. The dark forest "
        "stretches back to the west."
    };
    clearing.SetExit("west", "forest");

    Room gatehouse(
        "gatehouse",
        "IRON GATEHOUSE",
        "Stone pillars frame the northern exit. Beyond the bars, a gravel road leads to safety."
    );
    gatehouse.SetExit("south", "forest");

    rooms.emplace(forest.GetID(), move(forest));
    rooms.emplace(clearing.GetID(), move(clearing));
    rooms.emplace(gatehouse.GetID(), move(gatehouse));

    return rooms;
};