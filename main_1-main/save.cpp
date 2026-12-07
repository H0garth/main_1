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
           << character.Mp << ' '
           << character.maxMp << ' '
           << character.xp << ' '
           << character.xpToNextLevel << ' '
           << character.gold << '\n'
           << character.Move_1 << ' '
           << character.Move_2 << ' '
           << character.Move_3 << ' '
           << character.Move_4 << '\n';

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
                >> savedCharacter.Mp
                >> savedCharacter.maxMp
                >> savedCharacter.xp
                >> savedCharacter.xpToNextLevel
                >> savedCharacter.gold)) {
        return false;
    }

    // Move slots are optional for save files written by older builds.
    input >> ws;
    if (input.eof()) {
        savedCharacter.Move_1 = 0;
        savedCharacter.Move_2 = 1;
        savedCharacter.Move_3 = 2;
        savedCharacter.Move_4 = 3;
    } else {
        input >> savedCharacter.Move_1
              >> savedCharacter.Move_2
              >> savedCharacter.Move_3
              >> savedCharacter.Move_4;

        if (input.fail() && input.eof()) {
            savedCharacter.Move_1 = 0;
            savedCharacter.Move_2 = 1;
            savedCharacter.Move_3 = 2;
            savedCharacter.Move_4 = 3;
        } else if (input.fail()) {
            return false;
        }
    }

    character = savedCharacter;
    return true;
}