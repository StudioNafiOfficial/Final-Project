#pragma once
#include <string>
using namespace std;

class Bandit {
    private:
        string name;
        int encounterChancePercentage;
        
    public:
        Bandit(string name = "Forest Bandit", int encounterChancePercentage = 30); // 30% chance of entering a room
        const string& GetName() const;

        // returns true if a bandit ambushes the player
        bool ShouldAppear() const;

        // 50/50 fight roll: true = player wins, false = player loses
        bool ResolveFight() const;

        bool TryFlee(int fleeChancePercent = 65) const;
        
};