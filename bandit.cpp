#include "bandit.h"
#include <cstdlib>
using namespace std;

Bandit::Bandit(string name, int encounterChancePercentage) {
    this->name = name;
    this->encounterChancePercentage = encounterChancePercentage;
}

const string& Bandit::GetName() const {
    return name;
}

bool Bandit::ShouldAppear() const {
    // rand() % 100 gives 0..99
    return (rand() % 100) < encounterChancePercentage;
}

bool Bandit::ResolveFight() const {
    // 50/50 chance: 0 = lose, 1 = win
    return (rand() % 2) == 1;
}

bool Bandit::TryFlee(int fleeChancePercent) const {
    return (rand() % 100) < fleeChancePercent;
}
