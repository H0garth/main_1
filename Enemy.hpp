#pragma once
#include <string>
#include "rpg.hpp"      // needed so the enemy can hurt a Character
using namespace std;

// the three kinds of move an enemy can use
enum MoveType { ATTACK, DEFEND, BUFF };

class EnemyMove {
public:
    string name;
    MoveType type;
    int power;      // ATTACK: damage, DEFEND: damage blocked, BUFF: damage added
};

class Enemy {
public:
    string name;
    int hp;
    EnemyMove moves[3];   // the 3 move slots
    int buffBonus;        // extra damage gained from BUFF moves (lasts the whole fight)
    int shield;           // damage blocked while defending

    Enemy(const string& enemyName = "Enemy", int enemyHp = 10);

    void setMove(int slot, const string& moveName, MoveType type, int power);
    void useMove(int slot, Character& target);
    void takeTurn(Character& target);     // picks a random move and uses it

    bool isAlive() const;
    void takeDamage(int amount);
    void printStats() const;
    Enemy makecopy();
};

Enemy makeGoblin();
Enemy makeGolem();