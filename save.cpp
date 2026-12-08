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
           << character.Move_4 << ' '
           << character.questProgress << '\n'
           << character.attack << ' '
           << character.magic_attack << ' '
           << character.defence << ' '
           << character.className << '\n'
           << character.hpPotions << ' '
           << character.mpPotions << ' '
           << character.xpPotions << '\n';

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

    // defaults for older save files
    savedCharacter.questProgress = 0;
    savedCharacter.attack = 1.0;
    savedCharacter.magic_attack = 1.0;
    savedCharacter.defence = 1.0;
    savedCharacter.className = "Adventurer";
    savedCharacter.hpPotions = 0;
    savedCharacter.mpPotions = 0;
    savedCharacter.xpPotions = 0;

    // Move slots and quest progress are optional for older save files.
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
        if (input.fail()) {
            return false;
        }

        input >> ws;
        if (!input.eof()) {
            input >> savedCharacter.questProgress;
            if (input.fail()) {
                savedCharacter.questProgress = 0;
            }

            // the new stats: only used if all four are there
            double attack, magic_attack, defence;
            string className;
            if (input >> attack >> magic_attack >> defence >> className) {
                savedCharacter.attack = attack;
                savedCharacter.magic_attack = magic_attack;
                savedCharacter.defence = defence;
                savedCharacter.className = className;
            }

            input >> ws;
            input >> savedCharacter.hpPotions
                  >> savedCharacter.mpPotions
                  >> savedCharacter.xpPotions;
            if (input.fail()) {
                savedCharacter.hpPotions = 0;
                savedCharacter.mpPotions = 0;
                savedCharacter.xpPotions = 0;
            }
        }
    }

    character = savedCharacter;
    return true;
}

