#include "Enemy.hpp"
#include <iostream>

Enemy::Enemy(const string& enemyName, int enemyHp)
    : moves(3), nextMoveIndex(0) {
    name = enemyName;
    hp = enemyHp;
    buffBonus = 0;
    shield = 0;

    // default moves, change them with setMove()
    setMove(0, "Attack", ATTACK, 4);
    setMove(1, "Defend", DEFEND, 3);
    setMove(2, "Buff self", BUFF, 2);
}

void Enemy::setMove(int slot, const string& moveName, MoveType type, int power) {
    if (slot < 0) {
        return;
    }
    if (static_cast<size_t>(slot) >= moves.size()) {
        moves.resize(static_cast<size_t>(slot) + 1);
    }
    moves[slot].name = moveName;
    moves[slot].type = type;
    moves[slot].power = power;
}

int Enemy::useMove(int slot, Character& target, int targetShield) {
    if (slot < 0 || static_cast<size_t>(slot) >= moves.size()) {
        return 0;
    }

    shield = 0;                 // a previous defend wears off when the enemy acts again
    const EnemyMove& m = moves[slot];

    if (m.type == ATTACK) {
        int dmg = m.power + buffBonus;
        if (dmg < 0) {
            dmg = 0;
        }
        int blocked = targetShield;
        if (blocked < 0) {
            blocked = 0;
        }
        if (blocked > dmg) {
            blocked = dmg;
        }
        dmg -= blocked;
        target.hp -= dmg;
        if (target.hp < 0) {
            target.hp = 0;
        }
        cout << name << " uses " << m.name << " and deals " << dmg << " damage!" << endl;
        return blocked;
    }
    else if (m.type == DEFEND) {
        shield = m.power;
        cout << name << " uses " << m.name << " and braces for impact!" << endl;
    }
    else if (m.type == BUFF) {
        buffBonus += m.power;
        cout << name << " uses " << m.name << " and grows stronger!" << endl;
    }
    return 0;
}

int Enemy::takeTurn(Character& target, int targetShield) {
    int blocked = useMove(static_cast<int>(nextMoveIndex), target, targetShield);
    nextMoveIndex = (nextMoveIndex + 1) % moves.size();
    return blocked;
}

bool Enemy::isAlive() const {
    return hp > 0;
}

void Enemy::takeDamage(int amount) {
    amount -= shield;           // defending blocks some damage
    if (amount < 0) {
        amount = 0;
    }
    hp -= amount;
    if (hp < 0) {
        hp = 0;
    }
}

void Enemy::printStats() const {
    cout << "=== " << name << " ===" << endl
         << "HP:   " << hp << endl
         << "Buff: +" << buffBonus << endl;
}
Enemy makeGoblin() {
    Enemy goblin("Goblin", 25);
    goblin.setMove(0, "Slash", ATTACK, 5);
    goblin.setMove(1, "Defend", DEFEND, 3);
    goblin.setMove(2, "Buff self", BUFF, 2);
    goblin.setMove(3, "Buff self test test test", BUFF, 999);
    return goblin;
}

 Enemy makeGolem(){
    Enemy Golem("Golem", 60);
    Golem.setMove(0, "SMASH", ATTACK, 10);
    Golem.setMove(1, "Harden", DEFEND, 5);
    Golem.setMove(2, "Buff self", BUFF, 3);
    return Golem;
 }
 Enemy makePixie(){
    Enemy Pixie("Pixie", 40);
    Pixie.setMove(0, "setup strike", ATTACK, 5);
    Pixie.setMove(1, "Quick Slash", ATTACK, 15);
    Pixie.setMove(2, "Buff self", BUFF, 3);
    return Pixie;
 }
 Enemy makeMoon(){
    Enemy finalboss("The Moon", 120);
    finalboss.setMove(0, "Enhancement", BUFF, 10);
    finalboss.setMove(1, "Wind up", DEFEND, 0);
    finalboss.setMove(2, "Big Bang", ATTACK, 50);
    finalboss.setMove(3, "Defend", DEFEND, 10);
    return finalboss;
 }
 Enemy makeKnight(){
    Enemy Knight("Knight", 70);
    Knight.setMove(0, "Block", DEFEND, 7);
    Knight.setMove(1, "Gathers speed for Charge", BUFF, 6);
    Knight.setMove(2, "Gathers speed for Charge", BUFF, 6);
    Knight.setMove(3, "Collision", ATTACK, 20);
    return Knight;
 }
  Enemy makeQueen(){
   Enemy Queen("Queen", 80);
   Queen.setMove(0, "Ice bolt", ATTACK, 15) ;
   Queen.setMove(1, "fire bolt", ATTACK, 20) ;
   Queen.setMove(2, "Enhancement", BUFF, 10) ;
   return Queen; 
  }