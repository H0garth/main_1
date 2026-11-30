#include "save.h"

#include <fstream>
using namespace std;

bool saveGame(const Character& character, const string& filename) {
    ofstream output(filename);
    if (!output) {
        return false;
    }

    output << character.name << '\n'
           << character.level << ' '
           << character.hp << ' '
           << character.maxHp << ' '
           << character.attack << ' '
           << character.defense << ' '
           << character.xp << ' '
           << character.xpToNextLevel << ' '
           << character.gold << '\n';
    output.close();
    return output.good();
}

bool loadGame(Character& character, const string& filename) {
    ifstream input(filename);
    if (!input) {
        return false;
    }

    Character savedCharacter;
    if (!getline(input, savedCharacter.name) ||
        !(input >> savedCharacter.level
                >> savedCharacter.hp
                >> savedCharacter.maxHp
                >> savedCharacter.attack
                >> savedCharacter.defense
                >> savedCharacter.xp
                >> savedCharacter.xpToNextLevel
                >> savedCharacter.gold)) {
        return false;
    }

    character = savedCharacter;
    return true;
}