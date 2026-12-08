#pragma once
#include <string>
#include <vector>
#include "rpg.hpp"      // needed so the enemy can hurt a Character
using namespace std;

// the three kinds of move an enemy can use
enum MoveType { ATTACK, DEFEND, BUFF };

class EnemyMove {
public:
    string name;
    MoveType type = ATTACK;
    int power = 0;      // ATTACK: damage, DEFEND: damage blocked, BUFF: damage added
};

class Enemy {
public:
    string name;
    int hp;
    vector<EnemyMove> moves;
    int buffBonus;        // extra damage gained from BUFF moves (lasts the whole fight)
    int shield;           // damage blocked while defending

    Enemy(const string& enemyName = "Enemy", int enemyHp = 10);

    void setMove(int slot, const string& moveName, MoveType type, int power);
    int useMove(int slot, Character& target, int targetShield);
    int takeTurn(Character& target, int targetShield); // returns damage blocked

    bool isAlive() const;
    void takeDamage(int amount);
    void printStats() const;
    Enemy makecopy();

private:
    size_t nextMoveIndex;
};

Enemy makeGoblin();
Enemy makeGolem();
Enemy makePixie();
Enemy makeKnight();
Enemy makeMoon();
Enemy makeQueen();