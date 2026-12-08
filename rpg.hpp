#pragma once
#include <string>
using namespace std;
//Character class
class Character {
public:
    string name;
    string className;
    int level;
    int hp;
    int maxHp;
    int Mp;
    int maxMp;
    double attack; //physical attack multiplier
    double magic_attack; //magical attack multiplier
    double defence; //defense multiplier
    int xp;
    int xpToNextLevel;
    int gold;
    int hpPotions;
    int mpPotions;
    int xpPotions;
    int Move_1;
    int Move_2;
    int Move_3;
    int Move_4;
    int questProgress;
};
//RNG
int randomInt(int min, int max);

//Checking
Character createCharacter(const std::string& name, int hp, int mp);
Character createCharacter(const std::string& name, int hp, int mp,
                          double attack, double magic_attack, double defence);

// OLD (attack/defense version)
// Character createCharacter(const std::string& name, int hp, int attack, int defense);
bool isAlive(const Character& c);
void printStats(const Character& c);


//Levels

bool gainXp(Character& c, int amount);
void levelUp(Character& c);
